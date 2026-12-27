//
// Created by Jan Drewniok on 31.01.23.
//

#ifndef MNT_SIQAD_PLUGINS_SIQAD_PLUGIN_INTERFACE_HPP
#define MNT_SIQAD_PLUGINS_SIQAD_PLUGIN_INTERFACE_HPP

#include "logger.hpp"
#include "siqadconn.h"

#include <fiction/technology/sidb/charge_distribution.hpp>
#include <fiction/technology/sidb/layout.hpp>
#include <fiction/technology/sidb/model/charge_state.hpp>
#include <fiction/technology/sidb/model/simulation_parameters.hpp>
#include <fiction/technology/sidb/simulation/engine.hpp>
#include <fiction/technology/sidb/simulation/engines/clustercomplete.hpp>
#include <fiction/technology/sidb/simulation/engines/quickexact.hpp>
#include <fiction/technology/sidb/simulation/engines/quicksim.hpp>
#include <fiction/technology/sidb/simulation/result.hpp>
#include <fiction/utils/math/math_utils.hpp>

#include <fmt/format.h>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

/**
 * @brief Runs SiDB simulations from SiQAD problem files and exports their charge distributions.
 */
class siqad_plugin_interface
{
  public:
    /**
     * @brief Reads a SiQAD problem and its simulation parameters.
     * @param t_in_path Input problem file.
     * @param t_out_path Output simulation file.
     * @param verbose Enable SiQADConnector messages.
     * @param log_l Logging verbosity.
     * @param engine Simulation engine to invoke.
     * @throws std::invalid_argument if an exact engine receives a base other than 2 or 3.
     * @throws std::out_of_range if a lattice basis index is not 0 or 1.
     */
    siqad_plugin_interface(const std::string_view& t_in_path, const std::string_view& t_out_path,
                           const bool verbose = true, const int log_l = logger::MSG,
                           fiction::sidb::simulation::engine engine = fiction::sidb::simulation::engine::QUICKEXACT) :
            log_level{log_l},
            simulation_engine{engine}
    {
        sqconn = std::make_unique<phys::SiQADConnector>("", static_cast<std::string>(t_in_path),
                                                        static_cast<std::string>(t_out_path), verbose);
        initialize_fiction_layout();
    }

    /**
     * @brief Replaces the previous result with a new simulation.
     * @return EXIT_SUCCESS if charge distributions were found, otherwise EXIT_FAILURE.
     */
    int run_simulation()
    {
        simulation_results = {};
        if (simulation_engine == fiction::sidb::simulation::engine::QUICKEXACT)
        {
            simulation_results = fiction::sidb::simulation::engines::quickexact(layout, quickexact_params);
        }
        else if (simulation_engine == fiction::sidb::simulation::engine::QUICKSIM)
        {
            std::size_t invocations = 0;
            while (simulation_results.charge_distributions.empty() && invocations < 100)
            {
                invocations += 1;
                auto sim_results = fiction::sidb::simulation::engines::quicksim(layout, quicksim_params);
                if (sim_results.has_value())
                {
                    simulation_results = std::move(*sim_results);
                }
            }
        }
#if (FICTION_ALGLIB_ENABLED)
        else if (simulation_engine == fiction::sidb::simulation::engine::CLUSTERCOMPLETE)
        {
            simulation_results = fiction::sidb::simulation::engines::clustercomplete(layout, clustercomplete_params);
        }
#endif  // FICTION_ALGLIB_ENABLED

        return simulation_results.charge_distributions.empty() ? EXIT_FAILURE : EXIT_SUCCESS;
    }

    /**
     * @brief Exports unique charge distributions and matching SiDB positions in raster order.
     * @throws std::runtime_error if no charge distributions are available.
     */
    void write_simulation_results()
    {
        if (simulation_results.charge_distributions.empty())
        {
            throw std::runtime_error("Simulation produced no charge distributions");
        }

        // create the vector of strings for the db locations
        const auto& sites = simulation_results.lyt.sidbs();

        std::vector<std::pair<std::string, std::string>> dbl_data{};
        dbl_data.reserve(sites.size());

        for (const auto& site : sites)
        {
            const auto [x, y] = simulation_results.lyt.get_lattice().nm_position(site);
            dbl_data.emplace_back(std::to_string(x * 10), std::to_string(y * 10));
        }

        sqconn->setExport("db_loc", dbl_data);

        std::vector<std::vector<std::string>> db_dist_data{};
        db_dist_data.reserve(simulation_results.charge_distributions.size());

        std::map<std::vector<fiction::sidb::model::charge_state>, const fiction::sidb::charge_distribution*>
            unique_distributions{};
        for (const auto& distribution : simulation_results.charge_distributions)
        {
            unique_distributions.emplace(distribution.charge_states(), &distribution);
        }

        for (const auto& [charges, distribution] : unique_distributions)
        {
            db_dist_data.push_back({{
                fiction::sidb::model::charge_configuration_to_string(charges),  // config
                std::to_string(distribution->energy()),                         // energy
                "1",                                                            // occurrence freq
                "1",                                                            // metastability
                "3"  // 3-state (GUI still does not work for 2)
            }});
        }

        sqconn->setExport("db_charge", db_dist_data);

        sqconn->writeResultsXml();
    }
#if (FICTION_ALGLIB_ENABLED)
    /** @return ClusterComplete parameters for the next simulation. */
    [[nodiscard]] fiction::sidb::simulation::engines::clustercomplete_params& get_clustercomplete_params() noexcept
    {
        return clustercomplete_params;
    }
#endif  // FICTION_ALGLIB_ENABLED
    /** @return QuickExact parameters for the next simulation. */
    [[nodiscard]] fiction::sidb::simulation::engines::quickexact_params& get_quickexact_params() noexcept
    {
        return quickexact_params;
    }
    /** @return QuickSim parameters for the next simulation. */
    [[nodiscard]] fiction::sidb::simulation::engines::quicksim_params& get_quicksim_params() noexcept
    {
        return quicksim_params;
    }
    /**
     * @return Simulation results, valid until the next simulation or interface destruction.
     */
    [[nodiscard]] const fiction::sidb::simulation::result& get_simulation_results() const noexcept
    {
        return simulation_results;
    }
    /** @return Maximum SiDB count allowed by the SiQAD problem. */
    [[nodiscard]] uint64_t get_auto_fail() const
    {
        return auto_fail;
    }
    /** @return Number of SiDBs in the layout. */
    [[nodiscard]] uint64_t get_cell_num() const
    {
        return layout.num_dots();
    }

  private:
    /** @brief Reads SiQAD parameters and assigns the problem's SiDBs to the layout. */
    void initialize_fiction_layout()
    {
        logger log(log_level);

        // grab all physical locations
        log.debug() << "Grab all physical locations..." << '\n';

        auto* const db_collection = sqconn->dbCollection();

        for (const auto& db : *db_collection)
        {
            if (db->l != 0 && db->l != 1)
            {
                throw std::out_of_range("Invalid SiQAD lattice basis index");
            }

            const auto [x, y] = layout.get_lattice().nm_position({db->n, db->m, static_cast<int8_t>(db->l)});

            layout.assign_sidb({db->n, db->m, static_cast<int8_t>(db->l)});

            log.debug() << fmt::format("DB loc: x={}, y={}\n", x, y);
        }

        try
        {
            // QuickSim always uses two states. Its result records the base supplied by the caller.
            fiction::sidb::model::simulation_parameters params{2};
            if (simulation_engine != fiction::sidb::simulation::engine::QUICKSIM)
            {
                const auto base = sqconn->getParameter("base_number");
                if (base != "2" && base != "3")
                {
                    throw std::invalid_argument("SiQAD base_number must be 2 or 3");
                }
                params.base = base == "2" ? 2 : 3;
            }
            params.mu_minus = std::stod(sqconn->getParameter("muzm"));

            params.epsilon_r = fiction::utils::math::round_to_n_decimal_places(std::stod(sqconn->getParameter("eps_r")),
                                                                               2);  // round to two digits
            params.lambda_tf = std::stod(sqconn->getParameter("debye_length"));

            auto_fail = static_cast<uint64_t>(std::stoi(sqconn->getParameter("autofail")));

            if (simulation_engine == fiction::sidb::simulation::engine::QUICKEXACT)
            {
                quickexact_params.sim_params       = params;
                quickexact_params.global_potential = fiction::utils::math::round_to_n_decimal_places(
                    std::stod(sqconn->getParameter("glob_pot")), 6);  // round to six digits
                if (std::stoi(sqconn->getParameter("autodetection")) == 1)
                {
                    quickexact_params.base_number_detection =
                        fiction::sidb::simulation::engines::quickexact_params::automatic_base_number_detection::ON;
                }
                else
                {
                    quickexact_params.base_number_detection =
                        fiction::sidb::simulation::engines::quickexact_params::automatic_base_number_detection::OFF;
                }
            }
            else if (simulation_engine == fiction::sidb::simulation::engine::QUICKSIM)
            {
                const auto iteration_steps = static_cast<uint64_t>(std::stoi(sqconn->getParameter("iteration_steps")));
                const auto alpha           = std::stod(sqconn->getParameter("alpha"));
                quicksim_params =
                    fiction::sidb::simulation::engines::quicksim_params{.sim_params      = params,
                                                                        .iteration_steps = iteration_steps,
                                                                        .alpha           = alpha};

                // prevent number of threads to be negative
                if (const auto number_threads = static_cast<int64_t>(std::stod(sqconn->getParameter("num_threads")));
                    number_threads >= 0)
                {
                    // Update quicksim_params with number_threads
                    quicksim_params.number_threads = static_cast<uint64_t>(number_threads);
                }
            }
#if (FICTION_ALGLIB_ENABLED)
            else if (simulation_engine == fiction::sidb::simulation::engine::CLUSTERCOMPLETE)
            {
                clustercomplete_params.sim_params       = params;
                clustercomplete_params.global_potential = fiction::utils::math::round_to_n_decimal_places(
                    std::stod(sqconn->getParameter("glob_pot")), 6);  // round to six digits
                clustercomplete_params.validity_witness_partitioning_max_cluster_size_gss =
                    static_cast<uint64_t>(std::stoi(sqconn->getParameter("witness_partitioning_limit")));
                clustercomplete_params.num_overlapping_witnesses_limit_gss =
                    static_cast<uint64_t>(std::stoi(sqconn->getParameter("overlapping_witnesses_limit")));
                if (std::stoi(sqconn->getParameter("presim_stats")) == 1)
                {
                    clustercomplete_params.report_gss_stats =
                        fiction::sidb::simulation::engines::clustercomplete_params::ground_state_space_reporting::ON;
                }
                else
                {
                    clustercomplete_params.report_gss_stats =
                        fiction::sidb::simulation::engines::clustercomplete_params::ground_state_space_reporting::OFF;
                }

                // prevent number of threads to be negative
                if (const auto number_threads = static_cast<int64_t>(std::stod(sqconn->getParameter("num_threads")));
                    number_threads >= 0)
                {
                    // Update clustercomplete_params with number_threads
                    clustercomplete_params.available_threads = static_cast<uint64_t>(number_threads);
                }
            }
#endif  // FICTION_ALGLIB_ENABLED
            log.echo() << "Retrieval from SiQADConn complete." << '\n';
        }
        catch (...)
        {
            log.critical() << "Could not retrieve all parameters from SiQADConn." << '\n';
            throw;
        }
    }

    // Instances
    std::unique_ptr<phys::SiQADConnector> sqconn = nullptr;

    // variables
    uint64_t                          auto_fail{};
    int                               log_level{};
    fiction::sidb::layout             layout;
    fiction::sidb::simulation::result simulation_results;
#if (FICTION_ALGLIB_ENABLED)
    fiction::sidb::simulation::engines::clustercomplete_params clustercomplete_params{};
#endif  // FICTION_ALGLIB_ENABLED
    fiction::sidb::simulation::engines::quickexact_params quickexact_params{};
    fiction::sidb::simulation::engines::quicksim_params   quicksim_params{};
    fiction::sidb::simulation::engine                     simulation_engine{};
};

#endif  // MNT_SIQAD_PLUGINS_SIQAD_PLUGIN_INTERFACE_HPP
