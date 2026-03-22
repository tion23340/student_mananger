#ifndef CONFIG_H
#define CONFIG_H


#define VERSION 2

#if VERSION == 1
    #include "v1.h"
#elif VERSION == 2
    #include "v2.h"
#else
    #error "Invalid VERSION. Set VERSION to 1 or 2 in config.h"
#endif

#endif
