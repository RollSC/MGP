# Make commit hash available
include(GetGitRevisionDescription)
get_git_head_revision(GIT_REFSPEC GIT_SHA1)

# Make hostname available
include(GetHostname)
GetHostname(HOSTNAME)

# Make list of modified files available
include(GetModifiedGitFiles)
GetModifiedGitFiles(MODIFIED_FILES)

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/environment.cc.in" "${CMAKE_CURRENT_BINARY_DIR}/environment.cc" @ONLY)

file(GLOB_RECURSE KAMINPAR_COMMON_SOURCE_FILES CONFIGURE_DEPENDS
	*.cc *.h)

add_library(kaminpar_common OBJECT ${KAMINPAR_COMMON_SOURCE_FILES} "${CMAKE_CURRENT_BINARY_DIR}/environment.cc")
target_compile_definitions(kaminpar_common PUBLIC ${KAMINPAR_DEFINITIONS})
# target_compile_options(kaminpar_common PRIVATE ${KAMINPAR_WARNING_FLAGS})
# 仅在 MSVC 下过滤掉“裸 /W”，并显式设置一个合理的告警等级；其他编译器保持原有 KAMINPAR_WARNING_FLAGS 不变
if (MSVC)
  # 先把变量展开成列表，然后过滤掉单独的 "/W"
  set(_KAM_WFLAGS ${KAMINPAR_WARNING_FLAGS})
  if (_KAM_WFLAGS)
    list(FILTER _KAM_WFLAGS EXCLUDE REGEX "^/W$")
  endif()
  # 追加一个标准等级（不改变算法，仅避免 MSVC 因空等级报错）
  target_compile_options(kaminpar_common PRIVATE ${_KAM_WFLAGS} /W4)
else()
  target_compile_options(kaminpar_common PRIVATE ${KAMINPAR_WARNING_FLAGS})
endif()

# Link libraries
find_package(TBB REQUIRED) 
find_library(NUMA_LIB numa) # optional 

target_link_libraries(kaminpar_common PUBLIC TBB::tbb TBB::tbbmalloc kassert::kassert)
if (NUMA_LIB) 
    target_link_libraries(kaminpar_common PUBLIC ${NUMA_LIB})
endif ()

# === 从这里开始新增（紧跟在 target_link_libraries 后面）===
if (MSVC)
  # 1) 过滤当前目标自身的 COMPILE_OPTIONS 中的“裸 /W”（谨防其它地方又塞进来）
  get_target_property(_opts kaminpar_common COMPILE_OPTIONS)
  if(_opts)
    list(FILTER _opts EXCLUDE REGEX "^/W$")
    set_target_properties(kaminpar_common PROPERTIES COMPILE_OPTIONS "${_opts}")
  endif()

  # 2) 过滤依赖：kassert::kassert 的 INTERFACE_COMPILE_OPTIONS 中的“裸 /W”
  get_target_property(_kopts kassert::kassert INTERFACE_COMPILE_OPTIONS)
  if(_kopts)
    list(FILTER _kopts EXCLUDE REGEX "^/W$")
    set_property(TARGET kassert::kassert PROPERTY INTERFACE_COMPILE_OPTIONS "${_kopts}")
  endif()

  # 3) 明确给 MSVC 一个合法的告警等级（避免空等级）
  target_compile_options(kaminpar_common PRIVATE /W4)
endif()
# === 新增结束 ===

