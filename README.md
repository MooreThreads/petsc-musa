# petsc-musa

petsc-musa is maintained by Moore Threads as a MUSA adaptation of PETSc, a portable toolkit of data structures and routines for scalable scientific computation, including linear and nonlinear solvers.

## Source Lineage

- Upstream repository: https://gitlab.com/petsc/petsc
- Inherited source version: v3.25.1
- Upstream baseline commit: `a2381faa8f0b6e20d623a8ac8e894a6d1f71f216`
- MUSA migration ref: `origin/musa-petsc`
- MUSA migration commit: `17b7316c1337ae46dfb2deed814510b4127d3bdc`

## MUSA Adaptation

- adds a MUSA package configuration for the PETSc configure system
- adds a PETSc device header that maps CUDA-style runtime and math-library APIs to MUSA APIs
- extends the CUPM device abstraction so MUSA can be selected while retaining inherited backend support

The repository preserves the inherited upstream source structure unless a file is part of the MUSA adaptation. CUDA, CPU, Python, examples, tests, documentation, and third-party source material are retained so the published tree remains a complete source distribution.

## Dependencies

- Python configure tooling
- C and C++ compilers
- MUSA SDK with mcc
- muBLAS, muSPARSE, muSOLVER, muFFT, and muRAND
- MPI when enabled by the selected PETSc configuration

Install project-specific dependencies according to the inherited build files and use a MUSA SDK environment when building MUSA targets.

## Build

```bash
python3 configure --with-musa-dir=/usr/local/musa --with-cudac=/usr/local/musa/bin/mcc "--CUDAFLAGS=-mtgpu --cuda-gpu-arch=mp_31 -O3" "--CUDAPPFLAGS=-mtgpu --cuda-gpu-arch=mp_31" --with-cuda=0
make PETSC_DIR=$PWD PETSC_ARCH=arch-linux-c-opt all
```

These commands describe the static source build entry points. This publication workflow did not run a build or runtime test.

## Basic Usage

- configure PETSc with the MUSA SDK path and mcc compiler
- build and link PETSc applications through the standard PETSc build variables

## Repository Layout

- config/BuildSystem/config/packages/MUSA.py: MUSA SDK package detection
- include/petscdevice_musa.h: CUDA-to-MUSA device API mapping
- include/petscdevice_cupm.h: inherited CUPM abstraction integration

## Contributing

Contributions should keep MUSA-specific changes clearly scoped, preserve upstream attribution, and avoid removing inherited platform support unless a change is explicitly agreed for this fork.

## Attribution and License

This project is derived from PETSc at the source version and baseline listed above. Upstream copyright and notice material is retained in the source tree. See [LICENSE](LICENSE) for the Moore Threads license declaration for this MUSA adaptation and the inherited source license terms.
