/*
	nymphcast_client_npapi.h - NPAPI plugin for NymphCast Client functions.
	
*/


#ifndef NYMPHCAST_CLIENT_NPAPI_H
#define NYMPHCAST_CLIENT_NPAPI_H

// This just needs to include NPAPI headers, change the path to whatever works
// for you. Note that "XP_UNIX=1" is defined in the makefile so that the NPAPI
// headers know we're compiling for unix.
#include "npapi-sdk/headers/npapi.h"
#include "npapi-sdk/headers/npfunctions.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32 // Win32 and Mac. TODO: add Mac support.
NPError NP_Initialize(NPNetscapeFuncs* browserFuncs);
NPError NP_GetEntryPoints(NPPluginFuncs* pluginFuncs);
#else // Unix
NPError NP_Initialize(NPNetscapeFuncs* bFuncs, NPPluginFuncs* pFuncs);
#endif
NPError NP_Shutdown();

//char* NP_GetMIMEDescription(void);

NPError NPP_New(NPMIMEType pluginType, NPP instance, uint16_t mode, int16_t argc, char* argn[], char* argv[], NPSavedData* saved);
NPError NPP_Destroy(NPP instance, NPSavedData** save);
NPError NPP_SetWindow(NPP instance, NPWindow* window);
NPError NPP_NewStream(NPP instance, NPMIMEType type, NPStream* stream, NPBool seekable, uint16_t* stype);
NPError NPP_DestroyStream(NPP instance, NPStream* stream, NPReason reason);
int32_t NPP_WriteReady(NPP instance, NPStream* stream);
int32_t NPP_Write(NPP instance, NPStream* stream, int32_t offset, int32_t len, void* buffer);
void    NPP_StreamAsFile(NPP instance, NPStream* stream, const char* fname);
void    NPP_Print(NPP instance, NPPrint* platformPrint);
int16_t NPP_HandleEvent(NPP instance, void* event);
void    NPP_URLNotify(NPP instance, const char* URL, NPReason reason, void* notifyData);
NPError NPP_GetValue(NPP instance, NPPVariable variable, void *value);
NPError NPP_SetValue(NPP instance, NPNVariable variable, void *value);

#ifdef __cplusplus
}
#endif

#endif