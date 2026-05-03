#!/usr/bin/env python3

if __name__ == '__main__':
  import sys
  import os
  sys.path.insert(0, os.path.abspath('config'))
  import configure
  configure_options = [
    '--with-musa=1',
    '--with-musa-dir=/usr/local/musa',
    '--with-musa-arch=mp_22',
    '--with-cudac=/usr/local/musa/bin/mcc',
    '--CUDAFLAGS=-mtgpu --cuda-gpu-arch=mp_22',
    '--with-cuda=0',
    '--with-precision=double',
    '--with-debugging=0',
  ]
  configure.petsc_configure(configure_options)
