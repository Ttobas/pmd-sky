#include "overlay_29_022E15C8.h"

#include "directory_file_mngr.h"
#include "overlay_29_022E0F6C.h"


extern void UnloadFile(struct directory_open_result*);
extern void ov29_02335760();
extern void ov29_02335804();

void ov29_022E15C8()
{
    if (ov29_02353540.file_result.data != NULL)
    {
        UnloadFile(&ov29_02353540.file_result);
    }
    ov29_02335760();
    ov29_02335804();
    ov29_02353540.field_0x0 = NULL;
}

void ov29_022E1604()
{

}

struct trap* GetTrapInfo(struct entity *trap_entity)
{
    return trap_entity->info;
}