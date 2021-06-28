
#ifndef VA_MAGMA_H
#define VA_MAGMA_H

#include <va/va.h>
#include <magma.h>

#ifdef __cplusplus
extern "C" {
#endif

VADisplay
vaGetDisplayMagma(magma_device_t device);

#ifdef __cplusplus
}
#endif

#endif /* VA_MAGMA_H */
