// entry.cpp - DLL entry point and OpenXR loader interface for fox_apilayer
//
// This file implements the required entry points for an OpenXR API layer:
//   - xrNegotiateLoaderApiLayerInterface (exported, called by loader)
//   - xrCreateApiLayerInstance (called by loader to create instance)
//   - xrGetInstanceProcAddr (called by loader to resolve function pointers)
//   - DllMain
//
#include "pch.h"
#include "dispatch.h"

namespace fox_layer {

    // ===== Trampoline functions =====
    // These are the C-linkage entry points that forward to the layer singleton.

    // Forward declarations for all wrapped APIs
    #define DECLARE_TRAMPOLINE(funcName) \
        static XrResult XRAPI_CALL fox_##funcName

    // We generate individual trampoline functions for each OpenXR API.
    // Each one logs and forwards to the OpenXrApi virtual method.

    static XrResult XRAPI_CALL fox_xrDestroyInstance(XrInstance instance) {
        FOX_LOG_INFO("fox_apilayer -> xrDestroyInstance(instance=%llu)", (uint64_t)instance);
        auto* api = GetInstance();
        XrResult result = api->xrDestroyInstance(instance);
        ResetInstance();
        LogShutdown();
        return result;
    }

    static XrResult XRAPI_CALL fox_xrGetInstanceProperties(XrInstance instance, XrInstanceProperties* instanceProperties) {
        FOX_LOG_INFO("fox_apilayer -> xrGetInstanceProperties");
        return GetInstance()->xrGetInstanceProperties(instance, instanceProperties);
    }

    static XrResult XRAPI_CALL fox_xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData) {
        FOX_LOG_DEBUG("fox_apilayer -> xrPollEvent");
        return GetInstance()->xrPollEvent(instance, eventData);
    }

    static XrResult XRAPI_CALL fox_xrResultToString(XrInstance instance, XrResult value, char buffer[XR_MAX_RESULT_STRING_SIZE]) {
        FOX_LOG_DEBUG("fox_apilayer -> xrResultToString(value=%d)", value);
        return GetInstance()->xrResultToString(instance, value, buffer);
    }

    static XrResult XRAPI_CALL fox_xrStructureTypeToString(XrInstance instance, XrStructureType value, char buffer[XR_MAX_STRUCTURE_NAME_SIZE]) {
        FOX_LOG_DEBUG("fox_apilayer -> xrStructureTypeToString(value=%d)", value);
        return GetInstance()->xrStructureTypeToString(instance, value, buffer);
    }

    static XrResult XRAPI_CALL fox_xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId) {
        FOX_LOG_INFO("fox_apilayer -> xrGetSystem(formFactor=%d)", getInfo ? getInfo->formFactor : -1);
        return GetInstance()->xrGetSystem(instance, getInfo, systemId);
    }

    static XrResult XRAPI_CALL fox_xrGetSystemProperties(XrInstance instance, XrSystemId systemId, XrSystemProperties* properties) {
        FOX_LOG_INFO("fox_apilayer -> xrGetSystemProperties(systemId=%llu)", (uint64_t)systemId);
        return GetInstance()->xrGetSystemProperties(instance, systemId, properties);
    }

    static XrResult XRAPI_CALL fox_xrEnumerateEnvironmentBlendModes(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, uint32_t environmentBlendModeCapacityInput, uint32_t* environmentBlendModeCountOutput, XrEnvironmentBlendMode* environmentBlendModes) {
        FOX_LOG_INFO("fox_apilayer -> xrEnumerateEnvironmentBlendModes");
        return GetInstance()->xrEnumerateEnvironmentBlendModes(instance, systemId, viewConfigurationType, environmentBlendModeCapacityInput, environmentBlendModeCountOutput, environmentBlendModes);
    }

    static XrResult XRAPI_CALL fox_xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session) {
        FOX_LOG_INFO("fox_apilayer -> xrCreateSession");
        return GetInstance()->xrCreateSession(instance, createInfo, session);
    }

    static XrResult XRAPI_CALL fox_xrDestroySession(XrSession session) {
        FOX_LOG_INFO("fox_apilayer -> xrDestroySession(session=%llu)", (uint64_t)session);
        return GetInstance()->xrDestroySession(session);
    }

    static XrResult XRAPI_CALL fox_xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo) {
        FOX_LOG_INFO("fox_apilayer -> xrBeginSession(viewConfigurationType=%d)", beginInfo ? beginInfo->primaryViewConfigurationType : -1);
        return GetInstance()->xrBeginSession(session, beginInfo);
    }

    static XrResult XRAPI_CALL fox_xrEndSession(XrSession session) {
        FOX_LOG_INFO("fox_apilayer -> xrEndSession");
        return GetInstance()->xrEndSession(session);
    }

    static XrResult XRAPI_CALL fox_xrRequestExitSession(XrSession session) {
        FOX_LOG_INFO("fox_apilayer -> xrRequestExitSession");
        return GetInstance()->xrRequestExitSession(session);
    }

    static XrResult XRAPI_CALL fox_xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState) {
        FOX_LOG_DEBUG("fox_apilayer -> xrWaitFrame");
        return GetInstance()->xrWaitFrame(session, frameWaitInfo, frameState);
    }

    static XrResult XRAPI_CALL fox_xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo) {
        FOX_LOG_DEBUG("fox_apilayer -> xrBeginFrame");
        return GetInstance()->xrBeginFrame(session, frameBeginInfo);
    }

    static XrResult XRAPI_CALL fox_xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo) {
        FOX_LOG_DEBUG("fox_apilayer -> xrEndFrame");
        return GetInstance()->xrEndFrame(session, frameEndInfo);
    }

    static XrResult XRAPI_CALL fox_xrEnumerateReferenceSpaces(XrSession session, uint32_t spaceCapacityInput, uint32_t* spaceCountOutput, XrReferenceSpaceType* spaces) {
        FOX_LOG_INFO("fox_apilayer -> xrEnumerateReferenceSpaces");
        return GetInstance()->xrEnumerateReferenceSpaces(session, spaceCapacityInput, spaceCountOutput, spaces);
    }

    static XrResult XRAPI_CALL fox_xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space) {
        FOX_LOG_INFO("fox_apilayer -> xrCreateReferenceSpace(type=%d)", createInfo ? createInfo->referenceSpaceType : -1);
        return GetInstance()->xrCreateReferenceSpace(session, createInfo, space);
    }

    static XrResult XRAPI_CALL fox_xrGetReferenceSpaceBoundsRect(XrSession session, XrReferenceSpaceType referenceSpaceType, XrExtent2Df* bounds) {
        FOX_LOG_INFO("fox_apilayer -> xrGetReferenceSpaceBoundsRect");
        return GetInstance()->xrGetReferenceSpaceBoundsRect(session, referenceSpaceType, bounds);
    }

    static XrResult XRAPI_CALL fox_xrCreateActionSpace(XrSession session, const XrActionSpaceCreateInfo* createInfo, XrSpace* space) {
        FOX_LOG_INFO("fox_apilayer -> xrCreateActionSpace");
        return GetInstance()->xrCreateActionSpace(session, createInfo, space);
    }

    static XrResult XRAPI_CALL fox_xrLocateSpace(XrSpace space, XrSpace baseSpace, XrTime time, XrSpaceLocation* location) {
        FOX_LOG_DEBUG("fox_apilayer -> xrLocateSpace");
        return GetInstance()->xrLocateSpace(space, baseSpace, time, location);
    }

    static XrResult XRAPI_CALL fox_xrDestroySpace(XrSpace space) {
        FOX_LOG_INFO("fox_apilayer -> xrDestroySpace(space=%llu)", (uint64_t)space);
        return GetInstance()->xrDestroySpace(space);
    }

    static XrResult XRAPI_CALL fox_xrEnumerateViewConfigurations(XrInstance instance, XrSystemId systemId, uint32_t viewConfigurationTypeCapacityInput, uint32_t* viewConfigurationTypeCountOutput, XrViewConfigurationType* viewConfigurationTypes) {
        FOX_LOG_INFO("fox_apilayer -> xrEnumerateViewConfigurations");
        return GetInstance()->xrEnumerateViewConfigurations(instance, systemId, viewConfigurationTypeCapacityInput, viewConfigurationTypeCountOutput, viewConfigurationTypes);
    }

    static XrResult XRAPI_CALL fox_xrGetViewConfigurationProperties(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, XrViewConfigurationProperties* configurationProperties) {
        FOX_LOG_INFO("fox_apilayer -> xrGetViewConfigurationProperties(type=%d)", viewConfigurationType);
        return GetInstance()->xrGetViewConfigurationProperties(instance, systemId, viewConfigurationType, configurationProperties);
    }

    static XrResult XRAPI_CALL fox_xrEnumerateViewConfigurationViews(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, uint32_t viewCapacityInput, uint32_t* viewCountOutput, XrViewConfigurationView* views) {
        FOX_LOG_INFO("fox_apilayer -> xrEnumerateViewConfigurationViews");
        return GetInstance()->xrEnumerateViewConfigurationViews(instance, systemId, viewConfigurationType, viewCapacityInput, viewCountOutput, views);
    }

    static XrResult XRAPI_CALL fox_xrLocateViews(XrSession session, const XrViewLocateInfo* viewLocateInfo, XrViewState* viewState, uint32_t viewCapacityInput, uint32_t* viewCountOutput, XrView* views) {
        FOX_LOG_DEBUG("fox_apilayer -> xrLocateViews");
        return GetInstance()->xrLocateViews(session, viewLocateInfo, viewState, viewCapacityInput, viewCountOutput, views);
    }

    static XrResult XRAPI_CALL fox_xrEnumerateSwapchainFormats(XrSession session, uint32_t formatCapacityInput, uint32_t* formatCountOutput, int64_t* formats) {
        FOX_LOG_INFO("fox_apilayer -> xrEnumerateSwapchainFormats");
        return GetInstance()->xrEnumerateSwapchainFormats(session, formatCapacityInput, formatCountOutput, formats);
    }

    static XrResult XRAPI_CALL fox_xrCreateSwapchain(XrSession session, const XrSwapchainCreateInfo* createInfo, XrSwapchain* swapchain) {
        FOX_LOG_INFO("fox_apilayer -> xrCreateSwapchain(width=%u, height=%u, format=%lld)", createInfo ? createInfo->width : 0, createInfo ? createInfo->height : 0, createInfo ? createInfo->format : 0);
        return GetInstance()->xrCreateSwapchain(session, createInfo, swapchain);
    }

    static XrResult XRAPI_CALL fox_xrDestroySwapchain(XrSwapchain swapchain) {
        FOX_LOG_INFO("fox_apilayer -> xrDestroySwapchain(swapchain=%llu)", (uint64_t)swapchain);
        return GetInstance()->xrDestroySwapchain(swapchain);
    }

    static XrResult XRAPI_CALL fox_xrEnumerateSwapchainImages(XrSwapchain swapchain, uint32_t imageCapacityInput, uint32_t* imageCountOutput, XrSwapchainImageBaseHeader* images) {
        FOX_LOG_DEBUG("fox_apilayer -> xrEnumerateSwapchainImages");
        return GetInstance()->xrEnumerateSwapchainImages(swapchain, imageCapacityInput, imageCountOutput, images);
    }

    static XrResult XRAPI_CALL fox_xrAcquireSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageAcquireInfo* acquireInfo, uint32_t* index) {
        FOX_LOG_DEBUG("fox_apilayer -> xrAcquireSwapchainImage");
        return GetInstance()->xrAcquireSwapchainImage(swapchain, acquireInfo, index);
    }

    static XrResult XRAPI_CALL fox_xrWaitSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageWaitInfo* waitInfo) {
        FOX_LOG_DEBUG("fox_apilayer -> xrWaitSwapchainImage");
        return GetInstance()->xrWaitSwapchainImage(swapchain, waitInfo);
    }

    static XrResult XRAPI_CALL fox_xrReleaseSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageReleaseInfo* releaseInfo) {
        FOX_LOG_DEBUG("fox_apilayer -> xrReleaseSwapchainImage");
        return GetInstance()->xrReleaseSwapchainImage(swapchain, releaseInfo);
    }

    static XrResult XRAPI_CALL fox_xrStringToPath(XrInstance instance, const char* pathString, XrPath* path) {
        FOX_LOG_DEBUG("fox_apilayer -> xrStringToPath(path=%s)", pathString ? pathString : "null");
        return GetInstance()->xrStringToPath(instance, pathString, path);
    }

    static XrResult XRAPI_CALL fox_xrPathToString(XrInstance instance, XrPath path, uint32_t bufferCapacityInput, uint32_t* bufferCountOutput, char* buffer) {
        FOX_LOG_DEBUG("fox_apilayer -> xrPathToString");
        return GetInstance()->xrPathToString(instance, path, bufferCapacityInput, bufferCountOutput, buffer);
    }

    static XrResult XRAPI_CALL fox_xrCreateActionSet(XrInstance instance, const XrActionSetCreateInfo* createInfo, XrActionSet* actionSet) {
        FOX_LOG_INFO("fox_apilayer -> xrCreateActionSet(name=%s)", createInfo ? createInfo->actionSetName : "null");
        return GetInstance()->xrCreateActionSet(instance, createInfo, actionSet);
    }

    static XrResult XRAPI_CALL fox_xrDestroyActionSet(XrActionSet actionSet) {
        FOX_LOG_INFO("fox_apilayer -> xrDestroyActionSet");
        return GetInstance()->xrDestroyActionSet(actionSet);
    }

    static XrResult XRAPI_CALL fox_xrCreateAction(XrActionSet actionSet, const XrActionCreateInfo* createInfo, XrAction* action) {
        FOX_LOG_INFO("fox_apilayer -> xrCreateAction(name=%s)", createInfo ? createInfo->actionName : "null");
        return GetInstance()->xrCreateAction(actionSet, createInfo, action);
    }

    static XrResult XRAPI_CALL fox_xrDestroyAction(XrAction action) {
        FOX_LOG_INFO("fox_apilayer -> xrDestroyAction");
        return GetInstance()->xrDestroyAction(action);
    }

    static XrResult XRAPI_CALL fox_xrSuggestInteractionProfileBindings(XrInstance instance, const XrInteractionProfileSuggestedBinding* suggestedBindings) {
        FOX_LOG_INFO("fox_apilayer -> xrSuggestInteractionProfileBindings(countSuggestedBindings=%u)", suggestedBindings ? suggestedBindings->countSuggestedBindings : 0);
        return GetInstance()->xrSuggestInteractionProfileBindings(instance, suggestedBindings);
    }

    static XrResult XRAPI_CALL fox_xrAttachSessionActionSets(XrSession session, const XrSessionActionSetsAttachInfo* attachInfo) {
        FOX_LOG_INFO("fox_apilayer -> xrAttachSessionActionSets(countActionSets=%u)", attachInfo ? attachInfo->countActionSets : 0);
        return GetInstance()->xrAttachSessionActionSets(session, attachInfo);
    }

    static XrResult XRAPI_CALL fox_xrGetCurrentInteractionProfile(XrSession session, XrPath topLevelUserPath, XrInteractionProfileState* interactionProfile) {
        FOX_LOG_INFO("fox_apilayer -> xrGetCurrentInteractionProfile");
        return GetInstance()->xrGetCurrentInteractionProfile(session, topLevelUserPath, interactionProfile);
    }

    static XrResult XRAPI_CALL fox_xrGetActionStateBoolean(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateBoolean* state) {
        FOX_LOG_DEBUG("fox_apilayer -> xrGetActionStateBoolean");
        return GetInstance()->xrGetActionStateBoolean(session, getInfo, state);
    }

    static XrResult XRAPI_CALL fox_xrGetActionStateFloat(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateFloat* state) {
        FOX_LOG_DEBUG("fox_apilayer -> xrGetActionStateFloat");
        return GetInstance()->xrGetActionStateFloat(session, getInfo, state);
    }

    static XrResult XRAPI_CALL fox_xrGetActionStateVector2f(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateVector2f* state) {
        FOX_LOG_DEBUG("fox_apilayer -> xrGetActionStateVector2f");
        return GetInstance()->xrGetActionStateVector2f(session, getInfo, state);
    }

    static XrResult XRAPI_CALL fox_xrGetActionStatePose(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStatePose* state) {
        FOX_LOG_DEBUG("fox_apilayer -> xrGetActionStatePose");
        return GetInstance()->xrGetActionStatePose(session, getInfo, state);
    }

    static XrResult XRAPI_CALL fox_xrSyncActions(XrSession session, const XrActionsSyncInfo* syncInfo) {
        FOX_LOG_DEBUG("fox_apilayer -> xrSyncActions");
        return GetInstance()->xrSyncActions(session, syncInfo);
    }

    static XrResult XRAPI_CALL fox_xrEnumerateBoundSourcesForAction(XrSession session, const XrBoundSourcesForActionEnumerateInfo* enumerateInfo, uint32_t sourceCapacityInput, uint32_t* sourceCountOutput, XrPath* sources) {
        FOX_LOG_INFO("fox_apilayer -> xrEnumerateBoundSourcesForAction");
        return GetInstance()->xrEnumerateBoundSourcesForAction(session, enumerateInfo, sourceCapacityInput, sourceCountOutput, sources);
    }

    static XrResult XRAPI_CALL fox_xrGetInputSourceLocalizedName(XrSession session, const XrInputSourceLocalizedNameGetInfo* getInfo, uint32_t bufferCapacityInput, uint32_t* bufferCountOutput, char* buffer) {
        FOX_LOG_INFO("fox_apilayer -> xrGetInputSourceLocalizedName");
        return GetInstance()->xrGetInputSourceLocalizedName(session, getInfo, bufferCapacityInput, bufferCountOutput, buffer);
    }

    static XrResult XRAPI_CALL fox_xrApplyHapticFeedback(XrSession session, const XrHapticActionInfo* hapticActionInfo, const XrHapticBaseHeader* hapticFeedback) {
        FOX_LOG_INFO("fox_apilayer -> xrApplyHapticFeedback");
        return GetInstance()->xrApplyHapticFeedback(session, hapticActionInfo, hapticFeedback);
    }

    static XrResult XRAPI_CALL fox_xrStopHapticFeedback(XrSession session, const XrHapticActionInfo* hapticActionInfo) {
        FOX_LOG_INFO("fox_apilayer -> xrStopHapticFeedback");
        return GetInstance()->xrStopHapticFeedback(session, hapticActionInfo);
    }

    // ===== xrGetInstanceProcAddr: resolve function pointers =====

    static XrResult XRAPI_CALL fox_xrGetInstanceProcAddr(
        XrInstance instance,
        const char* name,
        PFN_xrVoidFunction* function)
    {
        if (!name || !function) {
            return XR_ERROR_VALIDATION_FAILURE;
        }

        *function = nullptr;

        std::string funcName(name);

        // Map function names to our trampoline functions
        #define CHECK_FUNC(n) if (funcName == #n) { *function = reinterpret_cast<PFN_xrVoidFunction>(fox_##n); return XR_SUCCESS; }

        CHECK_FUNC(xrDestroyInstance);
        CHECK_FUNC(xrGetInstanceProperties);
        CHECK_FUNC(xrPollEvent);
        CHECK_FUNC(xrResultToString);
        CHECK_FUNC(xrStructureTypeToString);
        CHECK_FUNC(xrGetSystem);
        CHECK_FUNC(xrGetSystemProperties);
        CHECK_FUNC(xrEnumerateEnvironmentBlendModes);
        CHECK_FUNC(xrCreateSession);
        CHECK_FUNC(xrDestroySession);
        CHECK_FUNC(xrBeginSession);
        CHECK_FUNC(xrEndSession);
        CHECK_FUNC(xrRequestExitSession);
        CHECK_FUNC(xrWaitFrame);
        CHECK_FUNC(xrBeginFrame);
        CHECK_FUNC(xrEndFrame);
        CHECK_FUNC(xrEnumerateReferenceSpaces);
        CHECK_FUNC(xrCreateReferenceSpace);
        CHECK_FUNC(xrGetReferenceSpaceBoundsRect);
        CHECK_FUNC(xrCreateActionSpace);
        CHECK_FUNC(xrLocateSpace);
        CHECK_FUNC(xrDestroySpace);
        CHECK_FUNC(xrEnumerateViewConfigurations);
        CHECK_FUNC(xrGetViewConfigurationProperties);
        CHECK_FUNC(xrEnumerateViewConfigurationViews);
        CHECK_FUNC(xrLocateViews);
        CHECK_FUNC(xrEnumerateSwapchainFormats);
        CHECK_FUNC(xrCreateSwapchain);
        CHECK_FUNC(xrDestroySwapchain);
        CHECK_FUNC(xrEnumerateSwapchainImages);
        CHECK_FUNC(xrAcquireSwapchainImage);
        CHECK_FUNC(xrWaitSwapchainImage);
        CHECK_FUNC(xrReleaseSwapchainImage);
        CHECK_FUNC(xrStringToPath);
        CHECK_FUNC(xrPathToString);
        CHECK_FUNC(xrCreateActionSet);
        CHECK_FUNC(xrDestroyActionSet);
        CHECK_FUNC(xrCreateAction);
        CHECK_FUNC(xrDestroyAction);
        CHECK_FUNC(xrSuggestInteractionProfileBindings);
        CHECK_FUNC(xrAttachSessionActionSets);
        CHECK_FUNC(xrGetCurrentInteractionProfile);
        CHECK_FUNC(xrGetActionStateBoolean);
        CHECK_FUNC(xrGetActionStateFloat);
        CHECK_FUNC(xrGetActionStateVector2f);
        CHECK_FUNC(xrGetActionStatePose);
        CHECK_FUNC(xrSyncActions);
        CHECK_FUNC(xrEnumerateBoundSourcesForAction);
        CHECK_FUNC(xrGetInputSourceLocalizedName);
        CHECK_FUNC(xrApplyHapticFeedback);
        CHECK_FUNC(xrStopHapticFeedback);

        #undef CHECK_FUNC

        // For functions we don't wrap, pass through to upstream
        auto* api = GetInstance();
        if (api && api->GetNextGetInstanceProcAddr()) {
            return api->GetNextGetInstanceProcAddr()(instance, name, function);
        }

        return XR_ERROR_FUNCTION_UNSUPPORTED;
    }

} // namespace fox_layer

// ===== Exported functions =====

extern "C" {

    // xrCreateApiLayerInstance - Called by the loader to create an XrInstance through this layer
    XrResult XRAPI_CALL xrCreateApiLayerInstance(
        const XrInstanceCreateInfo* instanceCreateInfo,
        const XrApiLayerCreateInfo* apiLayerInfo,
        XrInstance* instance)
    {
        fox_layer::LogInit(fox_layer::LayerName);
        FOX_LOG_INFO("=== xrCreateApiLayerInstance called for %s ===", fox_layer::LayerName.c_str());

        // Validate structures
        if (!instanceCreateInfo || !apiLayerInfo || !instance) {
            FOX_LOG_ERROR("Invalid parameters");
            return XR_ERROR_INITIALIZATION_FAILED;
        }

        if (apiLayerInfo->structType != XR_LOADER_INTERFACE_STRUCT_API_LAYER_CREATE_INFO ||
            apiLayerInfo->structVersion != XR_API_LAYER_CREATE_INFO_STRUCT_VERSION ||
            !apiLayerInfo->nextInfo) {
            FOX_LOG_ERROR("Invalid apiLayerInfo structure");
            return XR_ERROR_INITIALIZATION_FAILED;
        }

        if (apiLayerInfo->nextInfo->structType != XR_LOADER_INTERFACE_STRUCT_API_LAYER_NEXT_INFO ||
            apiLayerInfo->nextInfo->structVersion != XR_API_LAYER_NEXT_INFO_STRUCT_VERSION) {
            FOX_LOG_ERROR("Invalid nextInfo structure");
            return XR_ERROR_INITIALIZATION_FAILED;
        }

        // Log application info
        if (instanceCreateInfo->applicationInfo.applicationName[0]) {
            FOX_LOG_INFO("Application: %s (version %u)",
                         instanceCreateInfo->applicationInfo.applicationName,
                         instanceCreateInfo->applicationInfo.applicationVersion);
        }
        if (instanceCreateInfo->applicationInfo.engineName[0]) {
            FOX_LOG_INFO("Engine: %s (version %u)",
                         instanceCreateInfo->applicationInfo.engineName,
                         instanceCreateInfo->applicationInfo.engineVersion);
        }

        FOX_LOG_INFO("Requested API version: %u.%u.%u",
                     XR_VERSION_MAJOR(instanceCreateInfo->applicationInfo.apiVersion),
                     XR_VERSION_MINOR(instanceCreateInfo->applicationInfo.apiVersion),
                     XR_VERSION_PATCH(instanceCreateInfo->applicationInfo.apiVersion));

        // Log requested extensions
        for (uint32_t i = 0; i < instanceCreateInfo->enabledExtensionCount; i++) {
            FOX_LOG_INFO("Extension requested: %s", instanceCreateInfo->enabledExtensionNames[i]);
        }

        // Save the next layer's getInstanceProcAddr and createApiLayerInstance
        PFN_xrGetInstanceProcAddr nextGetInstanceProcAddr = apiLayerInfo->nextInfo->nextGetInstanceProcAddr;
        PFN_xrCreateApiLayerInstance nextCreateApiLayerInstance = apiLayerInfo->nextInfo->nextCreateApiLayerInstance;

        // Prepare chain info for the next layer
        XrApiLayerCreateInfo chainApiLayerInfo = *apiLayerInfo;
        chainApiLayerInfo.nextInfo = apiLayerInfo->nextInfo->next;

        // Call next layer/runtime to create the instance
        FOX_LOG_INFO("Calling next layer/runtime to create instance...");
        XrResult result = nextCreateApiLayerInstance(instanceCreateInfo, &chainApiLayerInfo, instance);

        if (XR_FAILED(result)) {
            FOX_LOG_ERROR("Next layer/runtime failed to create instance: %d", result);
            return result;
        }

        FOX_LOG_INFO("Instance created successfully: %llu", (uint64_t)*instance);

        // Initialize our dispatch table with the upstream function pointers
        auto* api = fox_layer::GetInstance();
        api->SetGetInstanceProcAddr(nextGetInstanceProcAddr, *instance);
        api->xrCreateInstance(instanceCreateInfo);

        FOX_LOG_INFO("fox_apilayer successfully chained into OpenXR API call chain!");

        return XR_SUCCESS;
    }

    // xrNegotiateLoaderApiLayerInterface - The main entry point called by the OpenXR loader
    __declspec(dllexport) XrResult XRAPI_CALL xrNegotiateLoaderApiLayerInterface(
        const XrNegotiateLoaderInfo* loaderInfo,
        const char* apiLayerName,
        XrNegotiateApiLayerRequest* apiLayerRequest)
    {
        fox_layer::LogInit(fox_layer::LayerName);
        FOX_LOG_INFO("=== xrNegotiateLoaderApiLayerInterface called ===");

        // Validate input
        if (!loaderInfo || !apiLayerRequest) {
            return XR_ERROR_INITIALIZATION_FAILED;
        }

        if (loaderInfo->structType != XR_LOADER_INTERFACE_STRUCT_LOADER_INFO ||
            loaderInfo->structVersion != XR_LOADER_INFO_STRUCT_VERSION ||
            loaderInfo->structSize != sizeof(XrNegotiateLoaderInfo)) {
            FOX_LOG_ERROR("Invalid loaderInfo structure");
            return XR_ERROR_INITIALIZATION_FAILED;
        }

        if (apiLayerRequest->structType != XR_LOADER_INTERFACE_STRUCT_API_LAYER_REQUEST ||
            apiLayerRequest->structVersion != XR_API_LAYER_INFO_STRUCT_VERSION ||
            apiLayerRequest->structSize != sizeof(XrNegotiateApiLayerRequest)) {
            FOX_LOG_ERROR("Invalid apiLayerRequest structure");
            return XR_ERROR_INITIALIZATION_FAILED;
        }

        // Verify layer name
        if (apiLayerName && std::string(apiLayerName) != fox_layer::LayerName) {
            FOX_LOG_ERROR("Layer name mismatch: expected %s, got %s",
                         fox_layer::LayerName.c_str(), apiLayerName);
            return XR_ERROR_INITIALIZATION_FAILED;
        }

        FOX_LOG_INFO("Loader API version range: %u.%u - %u.%u",
                     XR_VERSION_MAJOR(loaderInfo->minApiVersion),
                     XR_VERSION_MINOR(loaderInfo->minApiVersion),
                     XR_VERSION_MAJOR(loaderInfo->maxApiVersion),
                     XR_VERSION_MINOR(loaderInfo->maxApiVersion));
        FOX_LOG_INFO("Loader interface version range: %u - %u",
                     loaderInfo->minInterfaceVersion,
                     loaderInfo->maxInterfaceVersion);

        // Fill in our response
        apiLayerRequest->layerInterfaceVersion = XR_CURRENT_LOADER_API_LAYER_VERSION;
        apiLayerRequest->layerApiVersion = XR_CURRENT_API_VERSION;
        apiLayerRequest->getInstanceProcAddr = reinterpret_cast<PFN_xrGetInstanceProcAddr>(fox_layer::fox_xrGetInstanceProcAddr);
        apiLayerRequest->createApiLayerInstance = reinterpret_cast<PFN_xrCreateApiLayerInstance>(xrCreateApiLayerInstance);

        FOX_LOG_INFO("Layer negotiation successful! Layer version: %u, API version: %u.%u.%u",
                     fox_layer::LayerVersion,
                     XR_VERSION_MAJOR(XR_CURRENT_API_VERSION),
                     XR_VERSION_MINOR(XR_CURRENT_API_VERSION),
                     XR_VERSION_PATCH(XR_CURRENT_API_VERSION));

        return XR_SUCCESS;
    }

    // Optional: version string export
    __declspec(dllexport) const char* WINAPI getVersionString() {
        static std::string version = fox_layer::LayerPrettyName + " v" + std::to_string(fox_layer::LayerVersion);
        return version.c_str();
    }

} // extern "C"

// DllMain
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        break;
    case DLL_PROCESS_DETACH:
        fox_layer::ResetInstance();
        break;
    }
    return TRUE;
}
