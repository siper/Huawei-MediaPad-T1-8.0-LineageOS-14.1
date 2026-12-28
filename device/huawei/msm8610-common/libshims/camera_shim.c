#include <pthread.h>
#include <string.h>

/* Huawei camera HAL (Android 4.4 blob) expects symbols removed/changed in Android 7. */

const char camera_scene_mode_hwauto[] __asm__("_ZN7android16CameraParameters17SCENE_MODE_HWAUTOE") = "hwauto";

void *sensor_manager_instance __asm__("_ZN7android9SingletonINS_13SensorManagerEE9sInstanceE") = 0;
pthread_mutex_t sensor_manager_lock __asm__("_ZN7android9SingletonINS_13SensorManagerEE5sLockE") = PTHREAD_MUTEX_INITIALIZER;

void *camera_sensor_manager_ctor(void *self) __asm__("_ZN7android13SensorManagerC1Ev");
void *camera_sensor_manager_ctor(void *self)
{
    if (self)
        memset(self, 0, 36);
    return self;
}

int camera_sensor_get_list(void *self, const void ***list) __asm__("_ZNK7android13SensorManager13getSensorListEPPKPKNS_6SensorE");
int camera_sensor_get_list(void *self, const void ***list)
{
    if (list)
        *list = 0;
    return 0;
}

void camera_sensor_create_queue(void *ret, void *self) __asm__("_ZN7android13SensorManager16createEventQueueEv");
void camera_sensor_create_queue(void *ret, void *self)
{
    if (ret)
        *(void **)ret = 0;
}

void *camera_sensor_get_default(void *self, int type) __asm__("_ZN7android13SensorManager16getDefaultSensorEi");
void *camera_sensor_get_default(void *self, int type)
{
    return 0;
}

#define RESERVED_STUB(sym, name)     void name(void) __asm__(sym);     void name(void) {}

RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl1Ev", vres1)
RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl2Ev", vres2)
RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl3Ev", vres3)
RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl4Ev", vres4)
RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl5Ev", vres5)
RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl6Ev", vres6)
RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl7Ev", vres7)
RESERVED_STUB("_ZN7android10VectorImpl19reservedVectorImpl8Ev", vres8)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl1Ev", svres1)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl2Ev", svres2)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl3Ev", svres3)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl4Ev", svres4)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl5Ev", svres5)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl6Ev", svres6)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl7Ev", svres7)
RESERVED_STUB("_ZN7android16SortedVectorImpl25reservedSortedVectorImpl8Ev", svres8)
