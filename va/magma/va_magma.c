
#include "magma.h"
#include "sysdeps.h"
#include "va_backend.h"
#include "va_internal.h"

static int
va_DisplayContextIsValid(VADisplayContextP pDisplayContext)
{
    return 1;
}

static void
va_DisplayContextDestroy(VADisplayContextP pDisplayContext)
{
    if (!pDisplayContext)
        return;

    free(pDisplayContext->pDriverContext);
    free(pDisplayContext);
}

static VAStatus
va_DisplayContextGetDriverName(
    VADisplayContextP pDisplayContext,
    char            **driver_name_ptr
)
{
    *driver_name_ptr = strdup("iHD");
    return VA_STATUS_SUCCESS;
}


VADisplay
vaGetDisplayMagma(magma_device_t device)
{
    VADisplayContextP pDisplayContext = va_newDisplayContext();
    if (!pDisplayContext)
        return NULL;

    pDisplayContext->vaIsValid = va_DisplayContextIsValid;
    pDisplayContext->vaDestroy = va_DisplayContextDestroy;
    pDisplayContext->vaGetDriverName = va_DisplayContextGetDriverName;
    pDisplayContext->vaGetDriverNameByIndex = NULL;
    pDisplayContext->vaGetNumCandidates = NULL;

    VADriverContextP pDriverContext = va_newDriverContext(pDisplayContext);
    if (!pDriverContext)
        return NULL;

    pDriverContext->magma_device = device;

    return pDisplayContext;
}
