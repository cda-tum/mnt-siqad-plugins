# _MNT SiQAD Plugins_ &ndash; Physical Simulation of Silicon Dangling Bonds

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/cda-tum/mnt-siqad-plugins/main/docs/_static/mnt_light.svg" width="60%">
    <img src="https://raw.githubusercontent.com/cda-tum/mnt-siqad-plugins/main/docs/_static/mnt_dark.svg" width="60%" alt="Munich Nanotech Toolkit logo">
  </picture>
</p>

<p align="center">
  <a href="https://github.com/cda-tum/mnt-siqad-plugins/releases"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/github/v/release/cda-tum/mnt-siqad-plugins?label=Release&amp;color=0071b8&amp;style=flat-square&amp;logo=github&amp;logoColor=f0f6fc&amp;labelColor=212830"><img
    src="https://img.shields.io/github/v/release/cda-tum/mnt-siqad-plugins?label=Release&amp;color=0071b8&amp;style=flat-square&amp;logo=github&amp;logoColor=181717&amp;labelColor=e9eef4" alt="Latest MNT SiQAD Plugins release"></picture></a>
  <a href="https://github.com/cda-tum/mnt-siqad-plugins/actions/workflows/ci.yml"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/github/actions/workflow/status/cda-tum/mnt-siqad-plugins/ci.yml?branch=main&amp;event=push&amp;label=CI&amp;style=flat-square&amp;logo=githubactions&amp;labelColor=212830"><img
    src="https://img.shields.io/github/actions/workflow/status/cda-tum/mnt-siqad-plugins/ci.yml?branch=main&amp;event=push&amp;label=CI&amp;style=flat-square&amp;logo=githubactions&amp;labelColor=e9eef4" alt="CI status on main"></picture></a>
  <a href="https://github.com/cda-tum/mnt-siqad-plugins/blob/main/LICENSE"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/github/license/cda-tum/mnt-siqad-plugins?label=License&amp;color=0071b8&amp;style=flat-square&amp;logo=opensourceinitiative&amp;labelColor=212830"><img
    src="https://img.shields.io/github/license/cda-tum/mnt-siqad-plugins?label=License&amp;color=0071b8&amp;style=flat-square&amp;logo=opensourceinitiative&amp;labelColor=e9eef4" alt="MIT license"></picture></a>
  <a href="https://ieeexplore.ieee.org/document/11420323/"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/static/v1?label=IEEE%20Xplore&amp;message=ClusterComplete&amp;color=0071b8&amp;style=flat-square&amp;labelColor=212830"><img
    src="https://img.shields.io/static/v1?label=IEEE%20Xplore&amp;message=ClusterComplete&amp;color=0071b8&amp;style=flat-square&amp;labelColor=e9eef4" alt="ClusterComplete paper on IEEE Xplore"></picture></a>
  <a href="https://dl.acm.org/doi/10.1109/ASP-DAC58780.2024.10473946"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/static/v1?label=ACM&amp;message=QuickExact&amp;color=0071b8&amp;style=flat-square&amp;labelColor=212830"><img
    src="https://img.shields.io/static/v1?label=ACM&amp;message=QuickExact&amp;color=0071b8&amp;style=flat-square&amp;labelColor=e9eef4" alt="QuickExact paper on ACM"></picture></a>
  <a href="https://ieeexplore.ieee.org/document/10231266"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/static/v1?label=IEEE%20Xplore&amp;message=QuickSim&amp;color=0071b8&amp;style=flat-square&amp;labelColor=212830"><img
    src="https://img.shields.io/static/v1?label=IEEE%20Xplore&amp;message=QuickSim&amp;color=0071b8&amp;style=flat-square&amp;labelColor=e9eef4" alt="QuickSim paper on IEEE Xplore"></picture></a>
</p>

<p align="center">
  <a href="https://github.com/cda-tum/mnt-siqad-plugins/actions/workflows/ci.yml"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%90%A7%20Ubuntu&amp;label=Ubuntu&amp;style=flat-square&amp;logo=ubuntu&amp;labelColor=212830"><img
    src="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%90%A7%20Ubuntu&amp;label=Ubuntu&amp;style=flat-square&amp;logo=ubuntu&amp;labelColor=e9eef4" alt="Ubuntu status on main"></picture></a>
  <a href="https://github.com/cda-tum/mnt-siqad-plugins/actions/workflows/ci.yml"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%8D%8E%20macOS&amp;label=macOS&amp;style=flat-square&amp;logo=apple&amp;logoColor=f0f6fc&amp;labelColor=212830"><img
    src="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%8D%8E%20macOS&amp;label=macOS&amp;style=flat-square&amp;logo=apple&amp;logoColor=000000&amp;labelColor=e9eef4" alt="macOS status on main"></picture></a>
  <a href="https://github.com/cda-tum/mnt-siqad-plugins/actions/workflows/ci.yml"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%AA%9F%20Windows&amp;label=Windows&amp;style=flat-square&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPD94bWwgdmVyc2lvbj0iMS4wIiBlbmNvZGluZz0iVVRGLTgiPz4KPHN2ZyB2ZXJzaW9uPSIxLjEiIHZpZXdCb3g9IjAgMCAyMyAyMyIgeG1sbnM9Imh0dHA6Ly93d3cudzMub3JnLzIwMDAvc3ZnIj4KIDxwYXRoIGQ9Ik0xIDFoMTB2MTBIMXoiIGZpbGw9IiNmMzUzMjUiLz4KIDxwYXRoIGQ9Ik0xMiAxaDEwdjEwSDEyeiIgZmlsbD0iIzgxYmMwNiIvPgogPHBhdGggZD0iTTEgMTJoMTB2MTBIMXoiIGZpbGw9IiMwNWE2ZjAiLz4KIDxwYXRoIGQ9Ik0xMiAxMmgxMHYxMEgxMnoiIGZpbGw9IiNmZmJhMDgiLz4KPC9zdmc%2BCg%3D%3D&amp;labelColor=212830"><img
    src="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%AA%9F%20Windows&amp;label=Windows&amp;style=flat-square&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPD94bWwgdmVyc2lvbj0iMS4wIiBlbmNvZGluZz0iVVRGLTgiPz4KPHN2ZyB2ZXJzaW9uPSIxLjEiIHZpZXdCb3g9IjAgMCAyMyAyMyIgeG1sbnM9Imh0dHA6Ly93d3cudzMub3JnLzIwMDAvc3ZnIj4KIDxwYXRoIGQ9Ik0xIDFoMTB2MTBIMXoiIGZpbGw9IiNmMzUzMjUiLz4KIDxwYXRoIGQ9Ik0xMiAxaDEwdjEwSDEyeiIgZmlsbD0iIzgxYmMwNiIvPgogPHBhdGggZD0iTTEgMTJoMTB2MTBIMXoiIGZpbGw9IiMwNWE2ZjAiLz4KIDxwYXRoIGQ9Ik0xMiAxMmgxMHYxMEgxMnoiIGZpbGw9IiNmZmJhMDgiLz4KPC9zdmc%2BCg%3D%3D&amp;labelColor=e9eef4" alt="Windows status on main"></picture></a>
  <a href="https://github.com/cda-tum/mnt-siqad-plugins/actions/workflows/ci.yml"><picture><source media="(prefers-color-scheme: dark)"
    srcset="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%93%9D%20CodeQL%20Analysis&amp;label=CodeQL&amp;style=flat-square&amp;logo=github&amp;logoColor=f0f6fc&amp;labelColor=212830"><img
    src="https://img.shields.io/github/check-runs/cda-tum/mnt-siqad-plugins/main?nameFilter=%F0%9F%93%9D%20CodeQL%20Analysis&amp;label=CodeQL&amp;style=flat-square&amp;logo=github&amp;logoColor=181717&amp;labelColor=e9eef4" alt="CodeQL status on main"></picture></a>
</p>

The _Munich Nanotech Toolkit_ (_MNT_) brings three silicon dangling bond (SiDB) simulators from
[_fiction_](https://github.com/cda-tum/fiction) to the [SiQAD](https://github.com/siqad/siqad) GUI.
Use [_ClusterComplete_](https://www.math.ru.nl/~bosma/Students/WillemLambooyMSc.pdf) or
[_QuickExact_](https://www.cda.cit.tum.de/files/eda/2024_aspdac_efficient_exact_simulation.pdf)
to find all physically valid charge configurations.
Use [_QuickSim_](https://www.cda.cit.tum.de/files/eda/2023_ieeenano_quicksim_physical_simulation.pdf)
to estimate the ground state.

## Start with your task

| Task                             | Start here                                                                                     |
| -------------------------------- | ---------------------------------------------------------------------------------------------- |
| 💻 **Build the plugins**         | [Check the prerequisites](#quick-start) and [build all three engines](#building-the-plugins).  |
| ⚛️ **Run a simulation in SiQAD** | [Install the plugins](#installing-the-plugins-in-siqad) and [choose a simulator](#simulators). |
| 🧪 **Check a build**             | [Run the tests](#running-the-tests).                                                           |

## Simulators

### _ClusterComplete_

_ClusterComplete_ is an exact simulator,
i.e., it determines **all** physically valid charge configurations of a given layout with **100% accuracy**.

- The pre-simulation step offers configurability over some of its filtering endeavors: `Witness partitioning limit` and
  `Overlapping witness limit` (always smaller or equal than the former) control limits before an NP-complete sub-problem
  is being solved. The default values ensure that the factorial scaling in the latter parameter is not noticeable in the
  total runtime. For large simulation problems, it may be beneficial to raise these parameters---their effect can be
  quickly observed by setting `Show pre-simulation statistics` to `1` (on). This reveals a number that is proportional
  to the total runtime, and might be lowered for the given simulation problem when the aforementioned limits are raised.
- The `Instance count` parameter gives control over the number of threads used for the simulation.
  When set to `-1`, _ClusterComplete_ maximizes computational resources by utilizing all available threads, optimizing
  simulation efficiency.

### _QuickExact_

_QuickExact_ is an exact simulator,
i.e., it determines **all** physically valid charge configurations of a given layout with **100% accuracy**.

- The parameter `Simulation base number autodetection` determines whether the simulation should automatically assess and
  set the required base number before starting. When set to `0` (off), this feature is disabled. However, when set to
  `1` (on), the simulation evaluates the possibility of positively charged SiDBs occurring based on the provided
  physical
  parameters or the proximity of SiDBs. If there's a potential for positively charged SiDBs, the base number is
  dynamically set to 3. Otherwise, it is set to 2. This ensures that the simulation consistently delivers correct
  results.

### _QuickSim_

_QuickSim_ is an approximate 2-state simulator for determining the ground state of a given SiDB
layout.

- It enables the tuning of several simulation parameters: `Iteration steps` and `Alpha`. For gate layouts, there should
  be
  no need to adjust the default values. If no solution is found, however, `Iteration steps` can be increased
  or `Alpha` reduced to enable high-effort simulation.
- The `Instance count` parameter gives control over the number of threads used for the simulation.
  When set to `-1`, _QuickSim_ maximizes computational resources by utilizing all available threads, optimizing
  simulation efficiency.

## Quick Start

All you need is a `git` client, CMake 3.23 or newer, the [`Boost`](https://www.boost.org/) libraries, and a C++20 compiler.

Use Boost 1.70 or newer. On Ubuntu, install `libboost-all-dev` and `libtbb-dev`. On macOS, use `brew install boost`.
If CMake cannot find Boost, add `-DCMAKE_PREFIX_PATH=/path/to/boost` to the configure command.

### Building the plugins

CMake fetches the pinned revisions of _fiction_ and SiQADConn during configuration. After pulling changes,
rerun the configure command to pick up any new revisions.

```bash
git clone https://github.com/cda-tum/mnt-siqad-plugins.git
cd mnt-siqad-plugins
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

Run the remaining commands from the repository root. To use a local _fiction_ checkout, add
`-DFETCHCONTENT_SOURCE_DIR_FICTION=/path/to/fiction` to the configure command.

### Installing the plugins in SiQAD

[Build the plugins](#building-the-plugins) first. Run the following commands from the repository root.
Replace `/path/to/SiQAD/plugins` with the absolute path to the `plugins` directory of your SiQAD installation.
Install from `build/plugins` to copy only the engines and their supporting files.

```bash
cmake -S . -B build -DSIQAD_PLUGINS_ROOT="/path/to/SiQAD/plugins"
cmake --install build/plugins --config Release
```

CMake creates a directory for each engine (`clustercomplete`, `quickexact`, and `quicksim`) with its executable,
`.physeng` file, and `logo-mnt.png`. Restart SiQAD and check that all three engines appear in the engine list.

### Running the tests

Tests are off by default. Enable them to fetch Catch2 and build the test suite.

```bash
cmake -S . -B build -DMNT_SIQAD_PLUGINS_TEST=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

### Building _ClusterComplete_ with jemalloc

[jemalloc](https://fiction.readthedocs.io/en/latest/getting_started.html#usage-of-jemalloc) can speed up
_ClusterComplete_ but slow down _QuickSim_. Use a separate build directory and build only `clustercomplete`.
On Linux and macOS, the automatic jemalloc build needs Bash, Autoconf, and Make.
On Windows, install jemalloc before configuring.

```bash
cmake -S . -B cmake-build-jemalloc -DCMAKE_BUILD_TYPE=Release -DFICTION_ENABLE_JEMALLOC=ON
cmake --build cmake-build-jemalloc --config Release --target clustercomplete --parallel
```

To use this build in SiQAD, [install the three plugins](#installing-the-plugins-in-siqad) first and close SiQAD.
Copy `clustercomplete` (`clustercomplete.exe` on Windows) from `cmake-build-jemalloc/plugins/` into
`/path/to/SiQAD/plugins/clustercomplete/`, replacing only the executable. For multi-config generators such as
Visual Studio, copy it from `cmake-build-jemalloc/plugins/Release/` instead. Restart SiQAD.

## References

If you use _ClusterComplete_, _QuickExact_, or _QuickSim_ in your work, we would appreciate it if you cite the following
publications:

```bibtex
@inproceedings{drewniok2023quicksim,
  author={Drewniok, Jan and Walter, Marcel and Hang Ng, Samuel Sze and Walus, Konrad and Wille, Robert},
  title={{\emph{QuickSim}: Efficient \emph{and} Accurate Physical Simulation of Silicon Dangling Bond Logic}},
  year={2023},
  pages={817-822},
  doi={10.1109/NANO58406.2023.10231266}}

@inproceedings{drewniok2024quickexact,
  author={Drewniok, Jan and Walter, Marcel and Wille, Robert},
  title={{The Need for Speed: Efficient Exact Simulation of Silicon Dangling Bond Logic}},
  booktitle={Asia and South Pacific Design Automation Conference (ASP-DAC)},
  year={2024}}

@inproceedings{lambooy2026clustercomplete,
  author={Lambooy, Willem and Drewniok, Jan and Walter, Marcel and Wille, Robert},
  title={{Mastering the Exponential Complexity of Exact Physical Simulation of Silicon Dangling Bonds}},
  booktitle={Asia and South Pacific Design Automation Conference (ASP-DAC)},
  year={2026},
  doi={10.1109/ASP-DAC66049.2026.11420323}}
```
