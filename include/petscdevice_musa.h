#pragma once

#include <petscdevice.h>
#include <petscpkg_version.h>

/* MANSEC = Sys */

#if PetscDefined(HAVE_MUSA)
  #include <musa.h>
  #include <musa_runtime.h>
  #ifdef __cplusplus
  #include <mublas.h>
  #include <musparse.h>
  #include <musolverDn.h>
  #include <mufft.h>
  #include <murand.h>
  #endif

/* ================================================================ */
/* CUDA Runtime API -> MUSA Runtime API mapping                      */
/* ================================================================ */

/* Error codes and types */
#define cudaSuccess                        musaSuccess
#define cudaErrorNotReady                  musaErrorNotReady
#define cudaErrorDeviceAlreadyInUse        musaErrorDeviceAlreadyInUse
#define cudaErrorInsufficientDriver        musaErrorInsufficientDriver
#define cudaErrorInvalidValue              musaErrorInvalidValue
#define cudaErrorNoDevice                  musaErrorNoDevice
#define cudaErrorNoKernelImageForDevice    musaErrorNoKernelImageForDevice
#define cudaErrorSetOnActiveProcess        musaErrorSetOnActiveProcess
#define cudaErrorStubLibrary               musaErrorStubLibrary
#define cudaErrorMisalignedAddress         musaErrorMisalignedAddress

/* Device management */
#define cudaDeviceSynchronize              musaDeviceSynchronize
#define cudaDeviceReset                    musaDeviceReset
#define cudaGetDevice                      musaGetDevice
#define cudaSetDevice                      musaSetDevice
#define cudaGetDeviceCount                 musaGetDeviceCount
#define cudaGetDeviceProperties            musaGetDeviceProperties
#define cudaDeviceGetAttribute             musaDeviceGetAttribute
#define cudaDeviceGetStreamPriorityRange   musaDeviceGetStreamPriorityRange
#define cudaDeviceGetMemPool               musaDeviceGetMemPool
#define cudaSetDeviceFlags                 musaSetDeviceFlags
#define cudaGetDeviceFlags                 musaGetDeviceFlags
#define cudaDeviceBlockingSync             musaDeviceBlockingSync
#define cudaDeviceMapHost                  musaDeviceMapHost
#define cudaDevAttrClockRate               musaDevAttrClockRate
#define cudaDevAttrMemoryClockRate         musaDevAttrMemoryClockRate

/* Error handling */
#define cudaGetLastError                   musaGetLastError
#define cudaPeekAtLastError                musaPeekAtLastError
#define cudaGetErrorName                   musaGetErrorName
#define cudaGetErrorString                 musaGetErrorString

/* Memory management */
#define cudaMalloc                         musaMalloc
#define cudaMallocAsync                    musaMallocAsync
#define cudaMallocHost                     musaMallocHost
#define cudaMallocManaged                  musaMallocManaged
#define cudaFree                           musaFree
#define cudaFreeAsync                      musaFreeAsync
#define cudaFreeHost                       musaFreeHost
#define cudaHostAlloc                      musaHostAlloc
#define cudaHostAllocDefault               musaHostAllocDefault
#define cudaHostAllocMapped                musaHostAllocMapped
#define cudaHostAllocPortable              musaHostAllocPortable
#define cudaHostAllocWriteCombined         musaHostAllocWriteCombined
#define cudaMemAttachGlobal                musaMemAttachGlobal

/* Memory copy */
#define cudaMemcpy                         musaMemcpy
#define cudaMemcpyAsync                    musaMemcpyAsync
#define cudaMemset                         musaMemset
#define cudaMemsetAsync                    musaMemsetAsync
#define cudaMemcpyHostToDevice             musaMemcpyHostToDevice
#define cudaMemcpyDeviceToHost             musaMemcpyDeviceToHost
#define cudaMemcpyDeviceToDevice           musaMemcpyDeviceToDevice
#define cudaMemcpyHostToHost               musaMemcpyHostToHost
#define cudaMemcpyDefault                  musaMemcpyDefault

/* Memory info */
#define cudaMemoryTypeHost                 musaMemoryTypeHost
#define cudaMemoryTypeDevice               musaMemoryTypeDevice
#define cudaMemoryTypeManaged              musaMemoryTypeManaged
#define cudaPointerGetAttributes           musaPointerGetAttributes
#define cudaGetSymbolAddress               musaGetSymbolAddress

/* Memory pool */
#define cudaMemPoolSetAttribute            musaMemPoolSetAttribute
#define cudaMemPoolAttrReleaseThreshold    musaMemPoolAttrReleaseThreshold

/* Stream management */
#define cudaStreamCreate                   musaStreamCreate
#define cudaStreamCreateWithFlags          musaStreamCreateWithFlags
#define cudaStreamCreateWithPriority       musaStreamCreateWithPriority
#define cudaStreamDestroy                  musaStreamDestroy
#define cudaStreamSynchronize              musaStreamSynchronize
#define cudaStreamWaitEvent                musaStreamWaitEvent
#define cudaStreamQuery                    musaStreamQuery
#define cudaStreamGetFlags                 musaStreamGetFlags
#define cudaStreamDefault                  musaStreamDefault
#define cudaStreamNonBlocking              musaStreamNonBlocking

/* Event management */
#define cudaEventCreate                    musaEventCreate
#define cudaEventCreateWithFlags           musaEventCreateWithFlags
#define cudaEventDestroy                   musaEventDestroy
#define cudaEventRecord                    musaEventRecord
#define cudaEventSynchronize               musaEventSynchronize
#define cudaEventElapsedTime               musaEventElapsedTime
#define cudaEventQuery                     musaEventQuery
#define cudaEventDisableTiming             musaEventDisableTiming

/* Kernel launch */
#define cudaLaunchKernel                   musaLaunchKernel
#define cudaLaunchHostFunc                 musaLaunchHostFunc

/* Compiler macros */
#define __CUDACC__                         __MUSACC__
#define CUDART_VERSION                     MUSART_VERSION

/* Misc runtime */
#define cudaInit                           musaInit

  #define WaitForCUDA() musaDeviceSynchronize()

/* ================================================================ */
/* Type mappings (C++ only)                                          */
/* ================================================================ */
#ifdef __cplusplus
typedef musaError_t            cudaError_t;
typedef musaStream_t           cudaStream_t;
typedef musaEvent_t            cudaEvent_t;
typedef musaDeviceProp         cudaDeviceProp;
typedef musaPointerAttributes   cudaPointerAttributes;
typedef musaMemPool_t          cudaMemPool_t;
typedef musaMemPoolAttr        cudaMemPoolAttr;
typedef musaMemcpyKind         cudaMemcpyKind;
typedef musaMemoryType         cudaMemoryType;
typedef musaDeviceAttr         cudaDeviceAttr;
typedef musaHostFn_t           cudaHostFn_t;

typedef mublasHandle_t         cublasHandle_t;
typedef mublasStatus_t         cublasStatus_t;

typedef musparseHandle_t       cusparseHandle_t;
typedef musparseStatus_t       cusparseStatus_t;
typedef musparseMatDescr_t     cusparseMatDescr_t;

typedef musolverDnHandle_t     cusolverDnHandle_t;
typedef musolverStatus_t       cusolverStatus_t;

typedef mufftResult_t          cufftResult_t;
typedef mufftResult            cufftResult;
typedef mufftHandle            cufftHandle;
typedef mufftComplex           cufftComplex;

typedef murandGenerator_t      curandGenerator_t;
typedef murandStatus_t         curandStatus_t;
#endif /* __cplusplus */

/* ================================================================ */
/* cuBLAS -> muBLAS                                                  */
/* ================================================================ */
#define CUBLAS_STATUS_SUCCESS             MUBLAS_STATUS_SUCCESS
#define CUBLAS_STATUS_NOT_INITIALIZED     MUBLAS_STATUS_NOT_INITIALIZED
#define CUBLAS_STATUS_ALLOC_FAILED        MUBLAS_STATUS_ALLOC_FAILED
#define CUBLAS_OP_N                       MUBLAS_OP_N
#define CUBLAS_OP_T                       MUBLAS_OP_T
#define CUBLAS_OP_C                       MUBLAS_OP_C
#define CUBLAS_FILL_MODE_UPPER            MUBLAS_FILL_MODE_UPPER
#define CUBLAS_FILL_MODE_LOWER            MUBLAS_FILL_MODE_LOWER
#define CUBLAS_SIDE_LEFT                  MUBLAS_SIDE_LEFT
#define CUBLAS_SIDE_RIGHT                 MUBLAS_SIDE_RIGHT
#define CUBLAS_DIAG_NON_UNIT             MUBLAS_DIAG_NON_UNIT
#define CUBLAS_DIAG_UNIT                 MUBLAS_DIAG_UNIT
#define CUBLAS_POINTER_MODE_HOST          MUBLAS_POINTER_MODE_HOST
#define CUBLAS_POINTER_MODE_DEVICE        MUBLAS_POINTER_MODE_DEVICE
#define cublasCreate                      mublasCreate
#define cublasDestroy                     mublasDestroy
#define cublasSetStream                   mublasSetStream
#define cublasGetStream                   mublasGetStream
#define cublasSetPointerMode              mublasSetPointerMode
#define cublasGetPointerMode              mublasGetPointerMode
#define cublasDnrm2                       mublasDnrm2
#define cublasSnrm2                       mublasSnrm2
#define cublasDdot                        mublasDdot
#define cublasSdot                        mublasSdot
#define cublasDscal                       mublasDscal
#define cublasSscal                       mublasSscal
#define cublasDaxpy                       mublasDaxpy
#define cublasSaxpy                       mublasSaxpy
#define cublasDasum                       mublasDasum
#define cublasSasum                       mublasSasum
#define cublasIdamax                      mublasIdamax
#define cublasIsamax                      mublasIsamax
#define cublasDcopy                       mublasDcopy
#define cublasScopy                       mublasScopy
#define cublasDswap                       mublasDswap
#define cublasSswap                       mublasSswap
#define cublasDgemv                       mublasDgemv
#define cublasSgemv                       mublasSgemv
#define cublasDgemm                       mublasDgemm
#define cublasSgemm                       mublasSgemm
#define cublasDtrsm                       mublasDtrsm
#define cublasStrsm                       mublasStrsm
#define cublasDtrsv                       mublasDtrsv
#define cublasStrsv                       mublasStrsv
#define cublasZdotc                       mublasZdotc
#define cublasCdotc                       mublasCdotc
#define cublasDznrm2                      mublasDznrm2
#define cublasScnrm2                      mublasScnrm2
#define cublasZscal                       mublasZscal
#define cublasCscal                       mublasCscal
#define cublasZaxpy                       mublasZaxpy
#define cublasCaxpy                       mublasCaxpy
#define cublasDzasum                      mublasDzasum
#define cublasScasum                      mublasScasum
#define cublasIzamax                      mublasIzamax
#define cublasIcamax                      mublasIcamax
#define cublasZswap                       mublasZswap
#define cublasCswap                       mublasCswap
#define cublasZcopy                       mublasZcopy
#define cublasCcopy                       mublasCcopy
#define cublasZgemv                       mublasZgemv
#define cublasCgemv                       mublasCgemv
#define cublasZgemm                       mublasZgemm
#define cublasCgemm                       mublasCgemm
#define cublasZtrsm                       mublasZtrsm
#define cublasCtrsm                       mublasCtrsm
#define cublasZtrsv                       mublasZtrsv
#define cublasCtrsv                       mublasCtrsv

/* ================================================================ */
/* cuSPARSE -> muSPARSE                                              */
/* ================================================================ */
#define CUSPARSE_STATUS_SUCCESS              MUSPARSE_STATUS_SUCCESS
#define CUSPARSE_STATUS_NOT_INITIALIZED      MUSPARSE_STATUS_NOT_INITIALIZED
#define CUSPARSE_STATUS_ALLOC_FAILED         MUSPARSE_STATUS_ALLOC_FAILED
#define CUSPARSE_ORDER_COL                   MUSPARSE_ORDER_COL
#define CUSPARSE_ORDER_ROW                   MUSPARSE_ORDER_ROW
#define CUSPARSE_INDEX_32I                   MUSPARSE_INDEX_32I
#define CUSPARSE_INDEX_64I                   MUSPARSE_INDEX_64I
#define CUSPARSE_INDEX_BASE_ZERO             MUSPARSE_INDEX_BASE_ZERO
#define CUSPARSE_INDEX_BASE_ONE              MUSPARSE_INDEX_BASE_ONE
#define CUSPARSE_OPERATION_NON_TRANSPOSE     MUSPARSE_OPERATION_NON_TRANSPOSE
#define CUSPARSE_OPERATION_TRANSPOSE         MUSPARSE_OPERATION_TRANSPOSE
#define CUSPARSE_OPERATION_CONJUGATE_TRANSPOSE MUSPARSE_OPERATION_CONJUGATE_TRANSPOSE
#define CUSPARSE_MATRIX_TYPE_GENERAL         MUSPARSE_MATRIX_TYPE_GENERAL
#define CUSPARSE_FILL_MODE_LOWER             MUSPARSE_FILL_MODE_LOWER
#define CUSPARSE_FILL_MODE_UPPER             MUSPARSE_FILL_MODE_UPPER
#define CUSPARSE_DIAG_TYPE_NON_UNIT          MUSPARSE_DIAG_TYPE_NON_UNIT
#define CUSPARSE_DIAG_TYPE_UNIT              MUSPARSE_DIAG_TYPE_UNIT
#define cusparseCreate                       musparseCreate
#define cusparseDestroy                      musparseDestroy
#define cusparseSetStream                    musparseSetStream
#define cusparseGetStream                    musparseGetStream
#define cusparseCreateMatDescr               musparseCreateMatDescr
#define cusparseDestroyMatDescr              musparseDestroyMatDescr
#define cusparseSetMatType                   musparseSetMatType
#define cusparseSetMatIndexBase               musparseSetMatIndexBase
#define cusparseGetErrorName                 musparseGetErrorName
#define cusparseGetErrorString               musparseGetErrorString
#define CUSPARSE_VER_MAJOR                   MUSPARSE_VER_MAJOR
#define CUSPARSE_VER_MINOR                   MUSPARSE_VER_MINOR
#define DISABLE_CUSPARSE_DEPRECATED          DISABLE_MUSPARSE_DEPRECATED

/* ================================================================ */
/* cuSOLVER -> muSOLVER                                              */
/* ================================================================ */
#define CUSOLVER_STATUS_SUCCESS              MUSOLVER_STATUS_SUCCESS
#define CUSOLVER_STATUS_NOT_INITIALIZED      MUSOLVER_STATUS_NOT_INITIALIZED
#define CUSOLVER_STATUS_ALLOC_FAILED         MUSOLVER_STATUS_ALLOC_FAILED
#define CUSOLVER_STATUS_INTERNAL_ERROR       MUSOLVER_STATUS_INTERNAL_ERROR
#define cusolverDnCreate                     musolverDnCreate
#define cusolverDnDestroy                    musolverDnDestroy
#define cusolverDnSetStream                  musolverDnSetStream
#define cusolverDnGetStream                  musolverDnGetStream
#define cusolverDnDpotrf                     musolverDnDpotrf
#define cusolverDnSpotrf                     musolverDnSpotrf
#define cusolverDnZpotrf                     musolverDnZpotrf
#define cusolverDnCpotrf                     musolverDnCpotrf
#define cusolverDnDpotrf_bufferSize          musolverDnDpotrf_bufferSize
#define cusolverDnSpotrf_bufferSize          musolverDnSpotrf_bufferSize
#define cusolverDnZpotrf_bufferSize          musolverDnZpotrf_bufferSize
#define cusolverDnCpotrf_bufferSize          musolverDnCpotrf_bufferSize
#define cusolverDnDpotri                     musolverDnDpotri
#define cusolverDnSpotri                     musolverDnSpotri
#define cusolverDnZpotri                     musolverDnZpotri
#define cusolverDnCpotri                     musolverDnCpotri
#define cusolverDnDpotri_bufferSize          musolverDnDpotri_bufferSize
#define cusolverDnSpotri_bufferSize          musolverDnSpotri_bufferSize
#define cusolverDnZpotri_bufferSize          musolverDnZpotri_bufferSize
#define cusolverDnCpotri_bufferSize          musolverDnCpotri_bufferSize
#define cusolverDnDpotrs                     musolverDnDpotrs
#define cusolverDnSpotrs                     musolverDnSpotrs
#define cusolverDnZpotrs                     musolverDnZpotrs
#define cusolverDnCpotrs                     musolverDnCpotrs
#define cusolverDnDgetrf                     musolverDnDgetrf
#define cusolverDnSgetrf                     musolverDnSgetrf
#define cusolverDnZgetrf                     musolverDnZgetrf
#define cusolverDnCgetrf                     musolverDnCgetrf
#define cusolverDnDgetrf_bufferSize          musolverDnDgetrf_bufferSize
#define cusolverDnSgetrf_bufferSize          musolverDnSgetrf_bufferSize
#define cusolverDnZgetrf_bufferSize          musolverDnZgetrf_bufferSize
#define cusolverDnCgetrf_bufferSize          musolverDnCgetrf_bufferSize
#define cusolverDnDgetrs                     musolverDnDgetrs
#define cusolverDnSgetrs                     musolverDnSgetrs
#define cusolverDnZgetrs                     musolverDnZgetrs
#define cusolverDnCgetrs                     musolverDnCgetrs
#define cusolverDnDgeqrf                     musolverDnDgeqrf
#define cusolverDnSgeqrf                     musolverDnSgeqrf
#define cusolverDnZgeqrf                     musolverDnZgeqrf
#define cusolverDnCgeqrf                     musolverDnCgeqrf
#define cusolverDnDgeqrf_bufferSize          musolverDnDgeqrf_bufferSize
#define cusolverDnSgeqrf_bufferSize          musolverDnSgeqrf_bufferSize
#define cusolverDnZgeqrf_bufferSize          musolverDnZgeqrf_bufferSize
#define cusolverDnCgeqrf_bufferSize          musolverDnCgeqrf_bufferSize
#define cusolverDnDormqr                     musolverDnDormqr
#define cusolverDnSormqr                     musolverDnSormqr
#define cusolverDnZunmqr                     musolverDnZunmqr
#define cusolverDnCunmqr                     musolverDnCunmqr
#define cusolverDnDormqr_bufferSize          musolverDnDormqr_bufferSize
#define cusolverDnSormqr_bufferSize          musolverDnSormqr_bufferSize
#define cusolverDnZunmqr_bufferSize          musolverDnZunmqr_bufferSize
#define cusolverDnCunmqr_bufferSize          musolverDnCunmqr_bufferSize
#define cusolverDnDsytrf                     musolverDnDsytrf
#define cusolverDnSsytrf                     musolverDnSsytrf
#define cusolverDnZsytrf                     musolverDnZsytrf
#define cusolverDnCsytrf                     musolverDnCsytrf
#define cusolverDnDsytrf_bufferSize          musolverDnDsytrf_bufferSize
#define cusolverDnSsytrf_bufferSize          musolverDnSsytrf_bufferSize
#define cusolverDnZsytrf_bufferSize          musolverDnZsytrf_bufferSize
#define cusolverDnCsytrf_bufferSize          musolverDnCsytrf_bufferSize
#define cusolverDnDsyevjBatched              musolverDnDsyevjBatched
#define cusolverDnSsyevjBatched              musolverDnSsyevjBatched
#define cusolverDnDsyevjBatched_bufferSize   musolverDnDsyevjBatched_bufferSize
#define cusolverDnSsyevjBatched_bufferSize   musolverDnSsyevjBatched_bufferSize
#define cusolverDnCreateSyevjInfo            musolverDnCreateSyevjInfo
#define cusolverDnDestroySyevjInfo           musolverDnDestroySyevjInfo

/* ================================================================ */
/* cuFFT -> muFFT                                                    */
/* ================================================================ */
#define CUFFT_SUCCESS                        MUFFT_SUCCESS
#define CUFFT_SETUP_FAILED                   MUFFT_SETUP_FAILED
#define CUFFT_ALLOC_FAILED                   MUFFT_ALLOC_FAILED
#define cufftPlan1d                          mufftPlan1d
#define cufftPlan2d                          mufftPlan2d
#define cufftPlan3d                          mufftPlan3d
#define cufftDestroy                         mufftDestroy
#define cufftExecC2C                         mufftExecC2C
#define cufftExecZ2Z                         mufftExecZ2Z
#define cufftExecR2C                         mufftExecR2C
#define cufftExecC2R                         mufftExecC2R
#define cufftExecD2Z                         mufftExecD2Z
#define cufftExecZ2D                         mufftExecZ2D

/* ================================================================ */
/* cuRAND -> muRAND                                                  */
/* ================================================================ */
#define CURAND_STATUS_SUCCESS                MURAND_STATUS_SUCCESS
#define CURAND_STATUS_INITIALIZATION_FAILED  MURAND_STATUS_INITIALIZATION_FAILED
#define CURAND_STATUS_ALLOCATION_FAILED      MURAND_STATUS_ALLOCATION_FAILED
#define CURAND_RNG_PSEUDO_DEFAULT            MURAND_RNG_PSEUDO_DEFAULT
#define CURAND_ORDERING_PSEUDO_SEEDED        MURAND_ORDERING_PSEUDO_SEEDED
#define curandCreateGenerator                murandCreateGenerator
#define curandDestroyGenerator               murandDestroyGenerator
#define curandSetStream                      murandSetStream
#define curandSetPseudoRandomGeneratorSeed   murandSetPseudoRandomGeneratorSeed
#define curandSetGeneratorOrdering           murandSetGeneratorOrdering
#define curandGenerateUniform               murandGenerateUniform
#define curandGenerateUniformDouble          murandGenerateUniformDouble

/* ================================================================ */
/* NVML -> stub (MUSA has no NVML equivalent)                        */
/* ================================================================ */
#define PETSC_HAVE_NO_NVML 1

#ifdef __cplusplus
PETSC_EXTERN musaStream_t   PetscDefaultCudaStream;
PETSC_EXTERN PetscErrorCode PetscCUBLASGetHandle(mublasHandle_t *);
PETSC_EXTERN PetscErrorCode PetscCUSOLVERDnGetHandle(musolverDnHandle_t *);
PETSC_EXTERN PetscErrorCode PetscGetCurrentCUDAStream(musaStream_t *);

PETSC_EXTERN const char *PetscMUBLASGetErrorName(mublasStatus_t);
PETSC_EXTERN const char *PetscMUSOLVERGetErrorName(musolverStatus_t);
PETSC_EXTERN const char *PetscMUFFTGetErrorName(mufftResult);
#endif

/* Error checking macros (CUDA-named but routing to MUSA) */
  #define PetscCallCUDAVoid(...) \
    do { \
      const musaError_t _p_musa_err__ = __VA_ARGS__; \
      PetscCheckAbort(_p_musa_err__ == musaSuccess, PETSC_COMM_SELF, PETSC_ERR_GPU, "musa error %d (%s) : %s", (PetscErrorCode)_p_musa_err__, musaGetErrorName(_p_musa_err__), musaGetErrorString(_p_musa_err__)); \
    } while (0)

  #define PetscCallCUDA(...) \
    do { \
      const musaError_t _p_musa_err__ = __VA_ARGS__; \
      PetscCheck(_p_musa_err__ == musaSuccess, PETSC_COMM_SELF, PETSC_ERR_GPU, "musa error %d (%s) : %s", (PetscErrorCode)_p_musa_err__, musaGetErrorName(_p_musa_err__), musaGetErrorString(_p_musa_err__)); \
    } while (0)
  #define CHKERRCUDA(...) PetscCallCUDA(__VA_ARGS__)

  #define PetscCUDACheckLaunch \
    do { \
      PetscCallCUDA(musaGetLastError()); \
      PetscCallCUDA(musaDeviceSynchronize()); \
    } while (0)

  #define PetscCallCUBLAS(...) \
    do { \
      const mublasStatus_t _p_mublas_stat__ = __VA_ARGS__; \
      if (PetscUnlikely(_p_mublas_stat__ != MUBLAS_STATUS_SUCCESS)) { \
        const char *name = PetscMUBLASGetErrorName(_p_mublas_stat__); \
        if (((_p_mublas_stat__ == MUBLAS_STATUS_NOT_INITIALIZED) || (_p_mublas_stat__ == MUBLAS_STATUS_ALLOC_FAILED)) && PetscDeviceInitialized(PETSC_DEVICE_CUDA)) { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU_RESOURCE, "muBLAS error %d (%s). Reports not initialized or alloc failed; this indicates the GPU may have run out resources", (PetscErrorCode)_p_mublas_stat__, name); \
        } else { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU, "muBLAS error %d (%s)", (PetscErrorCode)_p_mublas_stat__, name); \
        } \
      } \
    } while (0)
  #define CHKERRCUBLAS(...) PetscCallCUBLAS(__VA_ARGS__)

  #define PetscCallCUSPARSE(...) \
    do { \
      const musparseStatus_t _p_musparse_stat__ = __VA_ARGS__; \
      if (PetscUnlikely(_p_musparse_stat__ != MUSPARSE_STATUS_SUCCESS)) { \
        PetscCheck((_p_musparse_stat__ != MUSPARSE_STATUS_NOT_INITIALIZED) && (_p_musparse_stat__ != MUSPARSE_STATUS_ALLOC_FAILED), PETSC_COMM_SELF, PETSC_ERR_GPU_RESOURCE, "muSPARSE errorcode %d: this indicates the GPU has run out resources", (int)_p_musparse_stat__); \
        SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU, "muSPARSE errorcode %d", (int)_p_musparse_stat__); \
      } \
    } while (0)
  #define CHKERRCUSPARSE(...) PetscCallCUSPARSE(__VA_ARGS__)

  #define PetscCallCUSOLVER(...) \
    do { \
      const musolverStatus_t _p_musolver_stat__ = __VA_ARGS__; \
      if (PetscUnlikely(_p_musolver_stat__ != MUSOLVER_STATUS_SUCCESS)) { \
        const char *name = PetscMUSOLVERGetErrorName(_p_musolver_stat__); \
        if (((_p_musolver_stat__ == MUSOLVER_STATUS_NOT_INITIALIZED) || (_p_musolver_stat__ == MUSOLVER_STATUS_ALLOC_FAILED) || (_p_musolver_stat__ == MUSOLVER_STATUS_INTERNAL_ERROR)) && PetscDeviceInitialized(PETSC_DEVICE_CUDA)) { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU_RESOURCE, "muSolver error %d (%s). This indicates the GPU may have run out resources", (PetscErrorCode)_p_musolver_stat__, name); \
        } else { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU, "muSolver error %d (%s)", (PetscErrorCode)_p_musolver_stat__, name); \
        } \
      } \
    } while (0)
  #define CHKERRCUSOLVER(...) PetscCallCUSOLVER(__VA_ARGS__)

  #define PetscCallCUFFT(...) \
    do { \
      const mufftResult_t _p_mufft_stat__ = __VA_ARGS__; \
      if (PetscUnlikely(_p_mufft_stat__ != MUFFT_SUCCESS)) { \
        const char *name = PetscMUFFTGetErrorName(_p_mufft_stat__); \
        if (((_p_mufft_stat__ == MUFFT_SETUP_FAILED) || (_p_mufft_stat__ == MUFFT_ALLOC_FAILED)) && PetscDeviceInitialized(PETSC_DEVICE_CUDA)) { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU_RESOURCE, "muFFT error %d (%s). this indicates the GPU has run out resources", (PetscErrorCode)_p_mufft_stat__, name); \
        } else { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU, "muFFT error %d (%s)", (PetscErrorCode)_p_mufft_stat__, name); \
        } \
      } \
    } while (0)
  #define CHKERRCUFFT(...) PetscCallCUFFT(__VA_ARGS__)

  #define PetscCallCURAND(...) \
    do { \
      const murandStatus_t _p_murand_stat__ = __VA_ARGS__; \
      if (PetscUnlikely(_p_murand_stat__ != MURAND_STATUS_SUCCESS)) { \
        if (((_p_murand_stat__ == MURAND_STATUS_INITIALIZATION_FAILED) || (_p_murand_stat__ == MURAND_STATUS_ALLOCATION_FAILED)) && PetscDeviceInitialized(PETSC_DEVICE_CUDA)) { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU_RESOURCE, "muRAND error %d. Reports not initialized or alloc failed; this indicates the GPU has run out resources", (PetscErrorCode)_p_murand_stat__); \
        } else { \
          SETERRQ(PETSC_COMM_SELF, PETSC_ERR_GPU, "muRAND error %d", (PetscErrorCode)_p_murand_stat__); \
        } \
      } \
    } while (0)
  #define CHKERRCURAND(...) PetscCallCURAND(__VA_ARGS__)

#endif /* PETSC_HAVE_MUSA */

#if PetscDefined(USING_NVCC) || PetscDefined(HAVE_MUSA)
  #undef PETSC_HOST_DECL
  #undef PETSC_DEVICE_DECL
  #undef PETSC_KERNEL_DECL
  #undef PETSC_SHAREDMEM_DECL
  #undef PETSC_FORCEINLINE
  #undef PETSC_CONSTMEM_DECL

  #define PETSC_HOST_DECL      __host__
  #define PETSC_DEVICE_DECL    __device__
  #define PETSC_KERNEL_DECL    __global__
  #define PETSC_SHAREDMEM_DECL __shared__
  #define PETSC_FORCEINLINE    __forceinline__
  #define PETSC_CONSTMEM_DECL  __constant__
#endif

#if !defined(PETSC_HOST_DECL)
  #define PETSC_HOST_DECL
  #define PETSC_DEVICE_DECL
  #define PETSC_KERNEL_DECL
  #define PETSC_SHAREDMEM_DECL
  #define PETSC_FORCEINLINE inline
  #define PETSC_CONSTMEM_DECL
#endif

#if !defined(PETSC_DEVICE_DEFINED_DECLS_PRIVATE)
  #define PETSC_DEVICE_DEFINED_DECLS_PRIVATE
  #define PETSC_HOSTDEVICE_DECL        PETSC_HOST_DECL PETSC_DEVICE_DECL
  #define PETSC_DEVICE_INLINE_DECL     PETSC_DEVICE_DECL PETSC_FORCEINLINE
  #define PETSC_HOSTDEVICE_INLINE_DECL PETSC_HOSTDEVICE_DECL PETSC_FORCEINLINE
#endif
