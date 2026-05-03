import config.package
import os

class Configure(config.package.Package):
  def __init__(self, framework):
    config.package.Package.__init__(self, framework)
    self.minversion        = '1.0.0'
    self.versionname       = 'MUSART_VERSION'
    self.versioninclude    = 'musart_version.h'
    self.requiresversion   = 1
    self.functions         = ['mublasCreate']
    self.includes          = ['mublas.h','mufft.h','musparse.h','musolverDn.h','murand.h','thrust/version.h']
    self.basicliblist      = [['libmusart.so']]
    self.mathliblist       = [['libmufft.so', 'libmublas.so','libmusparse.so','libmusolver.so','libmurand.so']]
    self.stubliblist       = [['libmusa.so']]
    self.liblist           = 'dummy'
    self.libDirs           = ['lib']
    self.precisions        = ['single','double']
    self.buildLanguages    = ['CUDA']
    self.devicePackage     = 1
    self.skipMPIDependency = 1
    return

  def setupHelp(self, help):
    import nargs
    config.package.Package.setupHelp(self, help)
    help.addArgument(
      'MUSA', '-with-musa-arch',
      nargs.ArgString(
        None, None,
        'MUSA architecture for code generation, for example mp_22 (S4000) or mp_31 (S5000)'
      )
    )
    return

  def __str__(self):
    output  = config.package.Package.__str__(self)
    if hasattr(self,'musaArch'):
      output += '  MUSA arch '+self.musaArch+'\n'
    return output

  def setupDependencies(self, framework):
    config.package.Package.setupDependencies(self, framework)
    self.scalarTypes  = framework.require('PETSc.options.scalarTypes',self)
    self.compilers    = framework.require('config.compilers',self)
    self.libraries    = framework.require('config.libraries', self)
    return

  def getSearchDirectories(self):
    yield os.path.join('/usr','local','musa')
    if 'MUSA_HOME' in os.environ:
      yield os.environ['MUSA_HOME']
    for i in config.package.Package.getSearchDirectories(self): yield i
    return

  def getIncludeDirs(self, prefix, includeDir):
    incDirs = config.package.Package.getIncludeDirs(self, prefix, includeDir)
    if not isinstance(incDirs, list):
      incDirs = [incDirs]
    return incDirs

  def generateLibList(self, directory):
    if not directory:
      self.liblist = [basicliblist+mathliblist for basicliblist in self.basicliblist for mathliblist in self.mathliblist]
      liblist = config.package.Package.generateLibList(self, directory)
      return liblist

    liblist = []
    musaLibDir = directory
    musaStubDir = os.path.join(directory, 'stubs')
    if os.path.isdir(musaLibDir):
      self.liblist = [basicliblist+mathliblist for basicliblist in self.basicliblist for mathliblist in self.mathliblist]
      musalibs = config.package.Package.generateLibList(self, musaLibDir)
      if os.path.isdir(musaStubDir):
        self.libraries.addRpathSkipDir(musaStubDir)
        self.liblist = self.stubliblist
        stublibs = config.package.Package.generateLibList(self, musaStubDir)
        liblist = [ml+sl for ml in musalibs for sl in stublibs]
      else:
        liblist = musalibs
    return liblist

  def checkSizeofVoidP(self):
    self.log.write('Checking if sizeof(void*) in CUDA (via MUSA mcc) is the same as with regular compiler\n')
    size = self.types.checkSizeof('void *', (8, 4), lang='CUDA', save=False)
    if size != self.types.sizes['void-p']:
      raise RuntimeError('MUSA Error: sizeof(void*) with MUSA compiler is ' + str(size) + ' which differs from sizeof(void*) with C compiler')
    return

  def configureTypes(self):
    import config.setCompilers
    if not self.getDefaultPrecision() in ['double', 'single']:
      raise RuntimeError('Must use either single or double precision with MUSA')
    self.checkSizeofVoidP()
    return

  def versionToStandardForm(self,ver):
    return ".".join(map(str,[int(ver)//10000, int(ver)//100%100, int(ver)%100]))

  def setMusaDir(self):
    import os
    self.pushLanguage('CUDA')
    petscMcc = self.getCompiler()
    self.popLanguage()

    if 'with-musa-dir' in self.argDB and os.path.exists(os.path.join(self.argDB['with-musa-dir'],'include','musa.h')):
      self.musaDir = self.argDB['with-musa-dir']
    elif os.path.exists('/usr/local/musa/include/musa.h'):
      self.musaDir = '/usr/local/musa'

    self.getExecutable(petscMcc,getFullPath=1,resultName='systemMcc')
    if hasattr(self,'systemMcc') and not hasattr(self, 'musaDir'):
      mccDir = os.path.dirname(self.systemMcc)
      d = os.path.dirname(mccDir)
      if os.path.exists(os.path.join(d,'include','musa.h')):
        self.musaDir = d

  def configureLibrary(self):
    import re

    self.setMusaDir()
    if not self.found: config.package.Package.configureLibrary(self)
    self.configureTypes()

    self.pushLanguage('CUDA')
    petscMcc = self.getCompiler()
    self.popLanguage()

    if 'with-musa-arch' in self.framework.argDB:
      self.musaArch = self.argDB['with-musa-arch']
    else:
      self.musaArch = 'mp_22'

    if hasattr(self,'musaArch'):
      self.setCompilers.CUDAFLAGS += ' -mtgpu --cuda-gpu-arch=' + self.musaArch + ' '

    self.addDefine('HAVE_CUPM','1')
    self.addDefine('HAVE_MUSA','1')
    self.addDefine('HAVE_CUDA_CLANG','1')

    self.addMakeMacro('CUDA_HOSTFLAGS','$(CXXCPPFLAGS) $(CUDA_CXXFLAGS) $(CUDA_DEPFLAGS) $(PETSC_CC_INCLUDES)')
    self.addMakeMacro('CUDA_PETSC_GENDEPS','true')
    return

  def configure(self, *args, **kwargs):
    super().configure(*args, **kwargs)
    return
