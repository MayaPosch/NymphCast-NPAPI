/*
	nymphcast_client_npapi.h - NPAPI plugin for NymphCast Client functions.
	
*/


#include "nymphcast_client_npapi.h"


#define PLUGIN_NAME        "NymphCast Client Plug-in"
#define PLUGIN_DESCRIPTION PLUGIN_NAME " for the NymphCast system."
#define PLUGIN_VERSION     "1.0.0.0"


// --- GLOBALS ---

/* Structure containing pointers to functions implemented by the browser. */
static NPNetscapeFuncs*	browser;
static NPObject*		so       = NULL;
static NPP				inst     = NULL;


// --- Scriptable ---

bool hasMethod(NPObject* obj, NPIdentifier methodName) {
	//logmsg("npsimple: hasMethod\n");
	return true;
}

bool invokeDefault(NPObject *obj, const NPVariant *args, uint32_t argCount, NPVariant *result) {
	//logmsg("npsimple: invokeDefault\n");
	result->type = NPVariantType_Int32;
	result->value.intValue = 42;
	return true;
}

bool invoke(NPObject* obj, NPIdentifier methodName, const NPVariant *args, uint32_t argCount, NPVariant *result) {
	//logmsg("npsimple: invoke\n");
	int error = 1;
	char *name = browser->utf8fromidentifier(methodName);
	if(name) {
		if(!strcmp(name, "foo")) {
			//logmsg("npsimple: invoke foo\n");
			return invokeDefault(obj, args, argCount, result);
		}
		else if(!strcmp(name, "callback")) {
			if(argCount == 1 && args[0].type == NPVariantType_Object) {
				static NPVariant v, r;
				const char kHello[] = "Hello";
				char *txt = (char *)browser->memalloc(strlen(kHello));

				//logmsg("npsimple: invoke callback function\n");
				memcpy(txt, kHello, strlen(kHello));
				STRINGN_TO_NPVARIANT(txt, strlen(kHello), v);
				/* INT32_TO_NPVARIANT(42, v); */
				if(browser->invokeDefault(inst, NPVARIANT_TO_OBJECT(args[0]), &v, 1, &r))
					return invokeDefault(obj, args, argCount, result);
			}
		}
	}
	
	// aim exception handling
	browser->setexception(obj, "exception during invocation");
	return false;
}

bool hasProperty(NPObject *obj, NPIdentifier propertyName) {
	//logmsg("npsimple: hasProperty\n");
	return false;
}

bool getProperty(NPObject *obj, NPIdentifier propertyName, NPVariant *result) {
	//logmsg("npsimple: getProperty\n");
	return false;
}

static NPClass npcRefObject = {
	NP_CLASS_STRUCT_VERSION,
	NULL,
	NULL,
	NULL,
	hasMethod,
	invoke,
	invokeDefault,
	hasProperty,
	getProperty,
	NULL,
	NULL,
};

// ---


// --- SET PLUGIN FUNCTIONS ---
void setPluginFunctions(NPPluginFuncs* &pluginFuncs) {
	pluginFuncs->newp = NPP_New;
	pluginFuncs->destroy = NPP_Destroy;
	pluginFuncs->setwindow = NPP_SetWindow;
	pluginFuncs->newstream = NPP_NewStream;
	pluginFuncs->destroystream = NPP_DestroyStream;
	pluginFuncs->asfile = NPP_StreamAsFile;
	pluginFuncs->writeready = NPP_WriteReady;
	pluginFuncs->write = (NPP_WriteProcPtr)NPP_Write;
	pluginFuncs->print = NPP_Print;
	pluginFuncs->event = NPP_HandleEvent;
	pluginFuncs->urlnotify = NPP_URLNotify;
	pluginFuncs->getvalue = NPP_GetValue;
	pluginFuncs->setvalue = NPP_SetValue;
}


#ifdef _WIN32 // Win32 and Mac
NPError NP_Initialize(NPNetscapeFuncs* browserFuncs) {
	// Save the browser function table.
	browser = browserFuncs;
	
	return NPERR_NO_ERROR;
}


NPError NP_GetEntryPoints(NPPluginFuncs* pluginFuncs) {
	// Check the size of the provided structure based on the offset of the
    // last member we need.
	if (pluginFuncs->size < (offsetof(NPPluginFuncs, setvalue) + sizeof(void*))) {
		return NPERR_INVALID_FUNCTABLE_ERROR;
	}

	setPluginFunctions(pluginFuncs);

	return NPERR_NO_ERROR;
}
#else // Unix
NPError NP_Initialize(NPNetscapeFuncs* bFuncs, NPPluginFuncs* pFuncs) {
	browser = bFuncs;

	// Check the size of the provided structure based on the offset of the
	// last member we need.
	if (pFuncs->size < (offsetof(NPPluginFuncs, setvalue) + sizeof(void*))) {
		return NPERR_INVALID_FUNCTABLE_ERROR;
	}

	setPluginFunctions(pFuncs);
	
	return NPERR_NO_ERROR;
}
#endif


// --- SHUTDOWN ---
NPError NP_Shutdown() {
	// TODO: 
	
	return NPERR_NO_ERROR;
}

const char* NP_GetMIMEDescription(void) {
	//logmsg("npsimple: NP_GetMIMEDescription\n");
	return "application/nymphcast-client:ncc:NymphCastClient plugin.";
}


// --- NEW ---
NPError NPP_New(NPMIMEType pluginType, NPP instance, uint16_t mode, int16_t argc, char* argn[], char* argv[], NPSavedData* saved) {
	// TODO:
	
	return NPERR_NO_ERROR;
}


// -- DESTROY ---
NPError NPP_Destroy(NPP instance, NPSavedData** save) {
	// TODO:
	
	return NPERR_NO_ERROR;
}


// --- SET WINDOW ---
NPError NPP_SetWindow(NPP instance, NPWindow* window) {
	// TODO: 
	
	return NPERR_NO_ERROR;
}


// --- NEW STREAM ---
NPError NPP_NewStream(NPP instance, NPMIMEType type, NPStream* stream, NPBool seekable, uint16_t* stype) {
	// TODO:
	
	return NPERR_NO_ERROR;
}


// --- DESTROY STREAM ---
NPError NPP_DestroyStream(NPP instance, NPStream* stream, NPReason reason) {
	// TODO:
	
	return NPERR_NO_ERROR;
}


// --- WRITE READY ---
int32_t NPP_WriteReady(NPP instance, NPStream* stream) {
	// TODO:
	
	return 0;
}


// --- WRITE ---
int32_t NPP_Write(NPP instance, NPStream* stream, int32_t offset, int32_t len, void* buffer) {
	// TODO:
	
	return 0;
}


// --- STREAM AS FILE ---
void NPP_StreamAsFile(NPP instance, NPStream* stream, const char* fname) {
	// TODO:
	
	
}


// --- PRINT ---
void NPP_Print(NPP instance, NPPrint* platformPrint) {
	// TODO:
	
	
}


// --- HANDLE EVENT ---
int16_t NPP_HandleEvent(NPP instance, void* event) {
	// TODO:
	
	return 0;
}


// --- URL NOTIFY ---
void NPP_URLNotify(NPP instance, const char* URL, NPReason reason, void* notifyData) {
	// TODO:
	
}


/* // --- NEW OBJECT ---
static MyScriptableNPObject* NewObject(NPP npp) {
	MyScriptableNPObject* newObj = (MyScriptableNPObject*) NPN_CreateObject(npp, &_npclass);
	return newObj;
}


// --- GET SCRIPTABLE OBJECT ---
NPObject* getScriptableObject() {
   NPObject* retval = 0;
   if (this->npobj != NULL) { retval = (NPObject*) this->npobj; }
   else 					{ retval = (NPObject*) MyScriptableNPObject::NewObject(inst); }

   NPN_RetainObject(retval);

   return retval;
} */


// --- GET VALUE ---
NPError NPP_GetValue(NPP instance, NPPVariable variable, void *value) {
	NPError rv = NPERR_NO_ERROR;
	switch(variable) {
		case NPPVpluginNameString:
			value = *((char**) value) = PLUGIN_NAME;
			break;
		case NPPVpluginDescriptionString:    // Plugin description
			*((char**) value) = PLUGIN_DESCRIPTION;
			break;
		case NPPVpluginScriptableNPObject:// Scriptable plugin interface (for accessing from JS)
			//*(NPObject**) value = this->getScriptableObject();
			if (!so) {
				so = browser->createobject(instance, &npcRefObject);
				browser->retainobject(so);
			}
			
			break;
		case NPPVpluginWindowBool:
			//*((PRBool*) value) = this->isWindowed;
			break;
		default:
			rv = NPERR_GENERIC_ERROR;
	}
	
	return rv;
}


// --- SET VALUE ---
NPError NPP_SetValue(NPP instance, NPNVariable variable, void *value) {
	// TODO:
	
	return NPERR_NO_ERROR;
}


