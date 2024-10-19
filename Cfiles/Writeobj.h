#ifndef WRITEOBJ_H
#define WRITEOBJ_H
#include "structs.h"


#ifdef __cplusplus
extern "C" {
#endif

void saveBrepObj(const brepObj *brep, const char *filename);

#ifdef __cplusplus
}
#endif

#endif // WRITEOBJ_H
