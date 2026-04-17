// dispatch.cpp - OpenXR API dispatch implementation
#include "pch.h"
#include "dispatch.h"

namespace fox_layer {

    static std::unique_ptr<OpenXrApi> g_instance;
    static std::mutex g_instanceMutex;

    OpenXrApi* GetInstance() {
        std::lock_guard<std::mutex> lock(g_instanceMutex);
        if (!g_instance) {
            g_instance.reset(CreateLayerInstance());
        }
        return g_instance.get();
    }

    void ResetInstance() {
        std::lock_guard<std::mutex> lock(g_instanceMutex);
        g_instance.reset();
    }

    // Helper macro to resolve upstream function pointer
    #define RESOLVE_PFN(funcName) \
        m_nextGetInstanceProcAddr(instance, #funcName, reinterpret_cast<PFN_xrVoidFunction*>(&m_##funcName))

    void OpenXrApi::SetGetInstanceProcAddr(PFN_xrGetInstanceProcAddr getInstanceProcAddr, XrInstance instance) {
        m_nextGetInstanceProcAddr = getInstanceProcAddr;
        m_instance = instance;

        // Resolve all upstream function pointers
        RESOLVE_PFN(xrDestroyInstance);
        RESOLVE_PFN(xrGetInstanceProperties);
        RESOLVE_PFN(xrPollEvent);
        RESOLVE_PFN(xrResultToString);
        RESOLVE_PFN(xrStructureTypeToString);
        RESOLVE_PFN(xrGetSystem);
        RESOLVE_PFN(xrGetSystemProperties);
        RESOLVE_PFN(xrEnumerateEnvironmentBlendModes);
        RESOLVE_PFN(xrCreateSession);
        RESOLVE_PFN(xrDestroySession);
        RESOLVE_PFN(xrBeginSession);
        RESOLVE_PFN(xrEndSession);
        RESOLVE_PFN(xrRequestExitSession);
        RESOLVE_PFN(xrWaitFrame);
        RESOLVE_PFN(xrBeginFrame);
        RESOLVE_PFN(xrEndFrame);
        RESOLVE_PFN(xrEnumerateReferenceSpaces);
        RESOLVE_PFN(xrCreateReferenceSpace);
        RESOLVE_PFN(xrGetReferenceSpaceBoundsRect);
        RESOLVE_PFN(xrCreateActionSpace);
        RESOLVE_PFN(xrLocateSpace);
        RESOLVE_PFN(xrDestroySpace);
        RESOLVE_PFN(xrEnumerateViewConfigurations);
        RESOLVE_PFN(xrGetViewConfigurationProperties);
        RESOLVE_PFN(xrEnumerateViewConfigurationViews);
        RESOLVE_PFN(xrLocateViews);
        RESOLVE_PFN(xrEnumerateSwapchainFormats);
        RESOLVE_PFN(xrCreateSwapchain);
        RESOLVE_PFN(xrDestroySwapchain);
        RESOLVE_PFN(xrEnumerateSwapchainImages);
        RESOLVE_PFN(xrAcquireSwapchainImage);
        RESOLVE_PFN(xrWaitSwapchainImage);
        RESOLVE_PFN(xrReleaseSwapchainImage);
        RESOLVE_PFN(xrStringToPath);
        RESOLVE_PFN(xrPathToString);
        RESOLVE_PFN(xrCreateActionSet);
        RESOLVE_PFN(xrDestroyActionSet);
        RESOLVE_PFN(xrCreateAction);
        RESOLVE_PFN(xrDestroyAction);
        RESOLVE_PFN(xrSuggestInteractionProfileBindings);
        RESOLVE_PFN(xrAttachSessionActionSets);
        RESOLVE_PFN(xrGetCurrentInteractionProfile);
        RESOLVE_PFN(xrGetActionStateBoolean);
        RESOLVE_PFN(xrGetActionStateFloat);
        RESOLVE_PFN(xrGetActionStateVector2f);
        RESOLVE_PFN(xrGetActionStatePose);
        RESOLVE_PFN(xrSyncActions);
        RESOLVE_PFN(xrEnumerateBoundSourcesForAction);
        RESOLVE_PFN(xrGetInputSourceLocalizedName);
        RESOLVE_PFN(xrApplyHapticFeedback);
        RESOLVE_PFN(xrStopHapticFeedback);
    }

    #undef RESOLVE_PFN

    // ===== Default implementations: just forward to upstream =====

    XrResult OpenXrApi::xrGetInstanceProcAddr(XrInstance instance, const char* name, PFN_xrVoidFunction* function) {
        return m_nextGetInstanceProcAddr(instance, name, function);
    }

    XrResult OpenXrApi::xrCreateInstance(const XrInstanceCreateInfo* createInfo) {
        // Note: actual instance creation is done in entry.cpp via chain
        return XR_SUCCESS;
    }

    XrResult OpenXrApi::xrDestroyInstance(XrInstance instance) {
        return m_xrDestroyInstance(instance);
    }

    XrResult OpenXrApi::xrGetInstanceProperties(XrInstance instance, XrInstanceProperties* instanceProperties) {
        return m_xrGetInstanceProperties(instance, instanceProperties);
    }

    XrResult OpenXrApi::xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData) {
        return m_xrPollEvent(instance, eventData);
    }

    XrResult OpenXrApi::xrResultToString(XrInstance instance, XrResult value, char buffer[XR_MAX_RESULT_STRING_SIZE]) {
        return m_xrResultToString(instance, value, buffer);
    }

    XrResult OpenXrApi::xrStructureTypeToString(XrInstance instance, XrStructureType value, char buffer[XR_MAX_STRUCTURE_NAME_SIZE]) {
        return m_xrStructureTypeToString(instance, value, buffer);
    }

    XrResult OpenXrApi::xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId) {
        return m_xrGetSystem(instance, getInfo, systemId);
    }

    XrResult OpenXrApi::xrGetSystemProperties(XrInstance instance, XrSystemId systemId, XrSystemProperties* properties) {
        return m_xrGetSystemProperties(instance, systemId, properties);
    }

    XrResult OpenXrApi::xrEnumerateEnvironmentBlendModes(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, uint32_t environmentBlendModeCapacityInput, uint32_t* environmentBlendModeCountOutput, XrEnvironmentBlendMode* environmentBlendModes) {
        return m_xrEnumerateEnvironmentBlendModes(instance, systemId, viewConfigurationType, environmentBlendModeCapacityInput, environmentBlendModeCountOutput, environmentBlendModes);
    }

    XrResult OpenXrApi::xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session) {
        return m_xrCreateSession(instance, createInfo, session);
    }

    XrResult OpenXrApi::xrDestroySession(XrSession session) {
        return m_xrDestroySession(session);
    }

    XrResult OpenXrApi::xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo) {
        return m_xrBeginSession(session, beginInfo);
    }

    XrResult OpenXrApi::xrEndSession(XrSession session) {
        return m_xrEndSession(session);
    }

    XrResult OpenXrApi::xrRequestExitSession(XrSession session) {
        return m_xrRequestExitSession(session);
    }

    XrResult OpenXrApi::xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState) {
        return m_xrWaitFrame(session, frameWaitInfo, frameState);
    }

    XrResult OpenXrApi::xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo) {
        return m_xrBeginFrame(session, frameBeginInfo);
    }

    XrResult OpenXrApi::xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo) {
        return m_xrEndFrame(session, frameEndInfo);
    }

    XrResult OpenXrApi::xrEnumerateReferenceSpaces(XrSession session, uint32_t spaceCapacityInput, uint32_t* spaceCountOutput, XrReferenceSpaceType* spaces) {
        return m_xrEnumerateReferenceSpaces(session, spaceCapacityInput, spaceCountOutput, spaces);
    }

    XrResult OpenXrApi::xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space) {
        return m_xrCreateReferenceSpace(session, createInfo, space);
    }

    XrResult OpenXrApi::xrGetReferenceSpaceBoundsRect(XrSession session, XrReferenceSpaceType referenceSpaceType, XrExtent2Df* bounds) {
        return m_xrGetReferenceSpaceBoundsRect(session, referenceSpaceType, bounds);
    }

    XrResult OpenXrApi::xrCreateActionSpace(XrSession session, const XrActionSpaceCreateInfo* createInfo, XrSpace* space) {
        return m_xrCreateActionSpace(session, createInfo, space);
    }

    XrResult OpenXrApi::xrLocateSpace(XrSpace space, XrSpace baseSpace, XrTime time, XrSpaceLocation* location) {
        return m_xrLocateSpace(space, baseSpace, time, location);
    }

    XrResult OpenXrApi::xrDestroySpace(XrSpace space) {
        return m_xrDestroySpace(space);
    }

    XrResult OpenXrApi::xrEnumerateViewConfigurations(XrInstance instance, XrSystemId systemId, uint32_t viewConfigurationTypeCapacityInput, uint32_t* viewConfigurationTypeCountOutput, XrViewConfigurationType* viewConfigurationTypes) {
        return m_xrEnumerateViewConfigurations(instance, systemId, viewConfigurationTypeCapacityInput, viewConfigurationTypeCountOutput, viewConfigurationTypes);
    }

    XrResult OpenXrApi::xrGetViewConfigurationProperties(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, XrViewConfigurationProperties* configurationProperties) {
        return m_xrGetViewConfigurationProperties(instance, systemId, viewConfigurationType, configurationProperties);
    }

    XrResult OpenXrApi::xrEnumerateViewConfigurationViews(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, uint32_t viewCapacityInput, uint32_t* viewCountOutput, XrViewConfigurationView* views) {
        return m_xrEnumerateViewConfigurationViews(instance, systemId, viewConfigurationType, viewCapacityInput, viewCountOutput, views);
    }

    XrResult OpenXrApi::xrLocateViews(XrSession session, const XrViewLocateInfo* viewLocateInfo, XrViewState* viewState, uint32_t viewCapacityInput, uint32_t* viewCountOutput, XrView* views) {
        return m_xrLocateViews(session, viewLocateInfo, viewState, viewCapacityInput, viewCountOutput, views);
    }

    XrResult OpenXrApi::xrEnumerateSwapchainFormats(XrSession session, uint32_t formatCapacityInput, uint32_t* formatCountOutput, int64_t* formats) {
        return m_xrEnumerateSwapchainFormats(session, formatCapacityInput, formatCountOutput, formats);
    }

    XrResult OpenXrApi::xrCreateSwapchain(XrSession session, const XrSwapchainCreateInfo* createInfo, XrSwapchain* swapchain) {
        return m_xrCreateSwapchain(session, createInfo, swapchain);
    }

    XrResult OpenXrApi::xrDestroySwapchain(XrSwapchain swapchain) {
        return m_xrDestroySwapchain(swapchain);
    }

    XrResult OpenXrApi::xrEnumerateSwapchainImages(XrSwapchain swapchain, uint32_t imageCapacityInput, uint32_t* imageCountOutput, XrSwapchainImageBaseHeader* images) {
        return m_xrEnumerateSwapchainImages(swapchain, imageCapacityInput, imageCountOutput, images);
    }

    XrResult OpenXrApi::xrAcquireSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageAcquireInfo* acquireInfo, uint32_t* index) {
        return m_xrAcquireSwapchainImage(swapchain, acquireInfo, index);
    }

    XrResult OpenXrApi::xrWaitSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageWaitInfo* waitInfo) {
        return m_xrWaitSwapchainImage(swapchain, waitInfo);
    }

    XrResult OpenXrApi::xrReleaseSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageReleaseInfo* releaseInfo) {
        return m_xrReleaseSwapchainImage(swapchain, releaseInfo);
    }

    XrResult OpenXrApi::xrStringToPath(XrInstance instance, const char* pathString, XrPath* path) {
        return m_xrStringToPath(instance, pathString, path);
    }

    XrResult OpenXrApi::xrPathToString(XrInstance instance, XrPath path, uint32_t bufferCapacityInput, uint32_t* bufferCountOutput, char* buffer) {
        return m_xrPathToString(instance, path, bufferCapacityInput, bufferCountOutput, buffer);
    }

    XrResult OpenXrApi::xrCreateActionSet(XrInstance instance, const XrActionSetCreateInfo* createInfo, XrActionSet* actionSet) {
        return m_xrCreateActionSet(instance, createInfo, actionSet);
    }

    XrResult OpenXrApi::xrDestroyActionSet(XrActionSet actionSet) {
        return m_xrDestroyActionSet(actionSet);
    }

    XrResult OpenXrApi::xrCreateAction(XrActionSet actionSet, const XrActionCreateInfo* createInfo, XrAction* action) {
        return m_xrCreateAction(actionSet, createInfo, action);
    }

    XrResult OpenXrApi::xrDestroyAction(XrAction action) {
        return m_xrDestroyAction(action);
    }

    XrResult OpenXrApi::xrSuggestInteractionProfileBindings(XrInstance instance, const XrInteractionProfileSuggestedBinding* suggestedBindings) {
        return m_xrSuggestInteractionProfileBindings(instance, suggestedBindings);
    }

    XrResult OpenXrApi::xrAttachSessionActionSets(XrSession session, const XrSessionActionSetsAttachInfo* attachInfo) {
        return m_xrAttachSessionActionSets(session, attachInfo);
    }

    XrResult OpenXrApi::xrGetCurrentInteractionProfile(XrSession session, XrPath topLevelUserPath, XrInteractionProfileState* interactionProfile) {
        return m_xrGetCurrentInteractionProfile(session, topLevelUserPath, interactionProfile);
    }

    XrResult OpenXrApi::xrGetActionStateBoolean(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateBoolean* state) {
        return m_xrGetActionStateBoolean(session, getInfo, state);
    }

    XrResult OpenXrApi::xrGetActionStateFloat(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateFloat* state) {
        return m_xrGetActionStateFloat(session, getInfo, state);
    }

    XrResult OpenXrApi::xrGetActionStateVector2f(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateVector2f* state) {
        return m_xrGetActionStateVector2f(session, getInfo, state);
    }

    XrResult OpenXrApi::xrGetActionStatePose(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStatePose* state) {
        return m_xrGetActionStatePose(session, getInfo, state);
    }

    XrResult OpenXrApi::xrSyncActions(XrSession session, const XrActionsSyncInfo* syncInfo) {
        return m_xrSyncActions(session, syncInfo);
    }

    XrResult OpenXrApi::xrEnumerateBoundSourcesForAction(XrSession session, const XrBoundSourcesForActionEnumerateInfo* enumerateInfo, uint32_t sourceCapacityInput, uint32_t* sourceCountOutput, XrPath* sources) {
        return m_xrEnumerateBoundSourcesForAction(session, enumerateInfo, sourceCapacityInput, sourceCountOutput, sources);
    }

    XrResult OpenXrApi::xrGetInputSourceLocalizedName(XrSession session, const XrInputSourceLocalizedNameGetInfo* getInfo, uint32_t bufferCapacityInput, uint32_t* bufferCountOutput, char* buffer) {
        return m_xrGetInputSourceLocalizedName(session, getInfo, bufferCapacityInput, bufferCountOutput, buffer);
    }

    XrResult OpenXrApi::xrApplyHapticFeedback(XrSession session, const XrHapticActionInfo* hapticActionInfo, const XrHapticBaseHeader* hapticFeedback) {
        return m_xrApplyHapticFeedback(session, hapticActionInfo, hapticFeedback);
    }

    XrResult OpenXrApi::xrStopHapticFeedback(XrSession session, const XrHapticActionInfo* hapticActionInfo) {
        return m_xrStopHapticFeedback(session, hapticActionInfo);
    }

} // namespace fox_layer
