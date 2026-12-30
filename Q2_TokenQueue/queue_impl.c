/* One compile flag chooses the implementation: -DUSE_LINKED */
#ifdef USE_LINKED
#include "queue_linked.c"
#else
#include "queue_array.c"
#endif
