Env:
- MALLOC_KEEP_AREAS = Disable tiny and small allocations area destruction to be reused later
- MALLOC_CHECK_DOUBLE_FREE = Protect against double free (light protection, if the page has been destroyed the free will page fault anyway)
- MALLOC_CHECK_PTR = Verify if the pointer is allocated before free and realloc
- MALLOC_HISTORY = Provide an allocation, free and realloc history
- MALLOC_SHOW_DUMP = Show memory dump in show_extended
- MALLOC_SHOW_FREE = Show free chunks in show_extended
- MALLOC_PERTURB_ = Fill the freed space with this value and the allocated space with its bitwise complementary
- MALLOC_ABORT_ON_ERROR = Quit on error
- MALLOC_ERROR_FD = Error output fd
