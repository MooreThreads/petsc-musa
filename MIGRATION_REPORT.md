# petsc-musa MIGRATION REPORT

This document summarizes the public MUSA adaptation for petsc-musa.

## Scope

petsc-musa inherits PETSc v3.25.1 from https://gitlab.com/petsc/petsc at baseline commit `a2381faa8f0b6e20d623a8ac8e894a6d1f71f216`. Moore Threads maintains the MUSA adaptation on `origin/musa-petsc` at commit `17b7316c1337ae46dfb2deed814510b4127d3bdc`.

## MUSA Integration

- adds a MUSA package configuration for the PETSc configure system
- adds a PETSc device header that maps CUDA-style runtime and math-library APIs to MUSA APIs
- extends the CUPM device abstraction so MUSA can be selected while retaining inherited backend support

## Build Integration

```bash
python3 configure --with-musa-dir=/usr/local/musa --with-cudac=/usr/local/musa/bin/mcc "--CUDAFLAGS=-mtgpu --cuda-gpu-arch=mp_31 -O3" "--CUDAPPFLAGS=-mtgpu --cuda-gpu-arch=mp_31" --with-cuda=0
make PETSC_DIR=$PWD PETSC_ARCH=arch-linux-c-opt all
```

The commands above identify the source build entry points for MUSA-enabled builds. They are provided for users of this repository and are not a record of validation performed during publication.

## Source Completeness

The upstream source layout is retained, including non-MUSA platform code, examples, tests, documentation, and third-party notices. Retaining that material preserves source completeness and upstream attribution.
