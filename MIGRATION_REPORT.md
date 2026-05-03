# PetSC MUSA 迁移报告

## 项目信息
- **项目名称**: PetSC (Portable, Extensible Toolkit for Scientific Computation)
- **版本**: v3.25.1
- **原始 GPU 后端**: CUDA, HIP, SYCL
- **目标 GPU 后端**: MUSA (摩尔线程)
- **MUSA SDK 版本**: 4.3.5
- **mcc 编译器版本**: 4.3.6
- **迁移状态**: 编译通过，check 验证通过

## 迁移策略

PetSC 已有 CUPM (CUDA/HIP) 抽象层，支持在 CUDA 和 HIP 之间共享代码。迁移策略是：
1. 创建 MUSA 配置包 (`MUSA.py`)，参照 CUDA.py 和 HIP.py
2. 利用 mcc 编译器的 `-mtgpu` 模式编译 `.cu` 文件（mcc 是 clang-based，与 cuda-clang 模式兼容）
3. 创建 `petscdevice_musa.h` 提供完整的 CUDA-to-MUSA API 映射（类型、函数、常量、错误码）
4. 修改 `petscdevice_cuda.h` 在检测到 `PETSC_HAVE_MUSA` 时引入 MUSA 头文件替代 CUDA 头文件
5. 定义 `HAVE_CUDA_CLANG` 使构建系统使用 clang 风格的编译参数而非 nvcc 的 `--compiler-options`

## 修改的文件

### 新增文件
- `config/BuildSystem/config/packages/MUSA.py` - MUSA 包配置模块（库检测、版本解析、架构标志）
- `include/petscdevice_musa.h` - MUSA 设备头文件，完整的 cuda->musa API 映射
- `config/examples/arch-musa.py` - MUSA 配置示例

### 修改的文件
- `include/petscdevice_cuda.h` - 添加 MUSA 条件分支（`PETSC_HAVE_MUSA` 时引入 MUSA 头文件）
- `include/petscdevice_cupm.h` - 添加 MUSA 到 CUPM 抽象层支持

## 在新环境中编译运行命令

```bash
cd /path/to/petsc

# 1. 配置（S4000 用 mp_22，S5000 用 mp_31）
python3 configure \
  --with-musa-dir=/usr/local/musa \
  --with-cudac=/usr/local/musa/bin/mcc \
  "--CUDAFLAGS=-mtgpu --cuda-gpu-arch=mp_22 -g -O3" \
  "--CUDAPPFLAGS=-mtgpu --cuda-gpu-arch=mp_22" \
  --with-cuda=0 \
  --with-mpi=0 \
  --with-fc=0 \
  --with-debugging=0 \
  --download-f2cblaslapack

# 2. 编译
make PETSC_DIR=/path/to/petsc PETSC_ARCH=arch-linux-c-opt all

# 3. 验证
make PETSC_DIR=/path/to/petsc PETSC_ARCH=arch-linux-c-opt check
```

## 验证结果

```
Running PETSc check examples to verify correct installation
Using PETSC_DIR=... and PETSC_ARCH=arch-linux-c-opt
C/C++ example src/snes/tutorials/ex19 run successfully with 1 MPI process
```

## 迁移中解决的关键问题

1. **mcc 编译器识别**: mcc 是 clang-based 编译器，需要 `-mtgpu` 标志编译 `.cu` 文件，且不支持 nvcc 的 `--compiler-options` 语法
2. **CUDA API 映射**: 通过 `petscdevice_musa.h` 中约200个 `#define` 宏和 `typedef` 实现 cudaXxx->musaXxx 的完整映射
3. **C/C++ 头文件兼容**: MUSA 库头文件（如 `mublas.h`）内部使用 C++ STL，用 `#ifdef __cplusplus` 保护避免 C 编译器包含
4. **构建系统适配**: 定义 `HAVE_CUDA_CLANG` 让 PetSC 使用 clang 风格的 `CUDA_HOSTFLAGS`，而非 nvcc 的 `--compiler-options`
5. **类型名差异**: MUSA SDK 中部分类型名与 CUDA 不完全对称（如 `musaPointerAttributes` 而非 `musaPointerAttribute_t`），逐一修正

## CUDA 依赖库映射

| CUDA 库 | MUSA 对应库 | 状态 |
|---------|------------|------|
| libcudart | libmusart | 已映射 |
| libcublas | libmublas | 已映射 |
| libcusparse | libmusparse | 已映射 |
| libcusolver | libmusolver | 已映射 |
| libcufft | libmufft | 已映射 |
| libcurand | libmurand | 已映射 |
| Thrust | Thrust (MUSA 提供) | 已映射 |
| nvml | 无等价物 | 标记为 PETSC_HAVE_NO_NVML |

## Git 分支
- `official-petsc`: 官方源码分支（未修改）
- `musa-petsc`: MUSA 迁移分支（当前工作分支）

## 分支清理

提交前请执行：
```bash
rm -rf arch-linux-c-opt/
rm -f scan_cuda_api.sh run_configure.sh run_build.sh cleanup.sh
git add -A
git commit -m "musify: add MUSA GPU backend support for Moore Threads"
```
