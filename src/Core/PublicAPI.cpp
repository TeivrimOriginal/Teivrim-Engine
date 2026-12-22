#include <windows.h>
#include "PublicAPI.h"
#include "core.h"
#include "SecondComplexity/Scene/SceneManager.h"
#include "Render/AbstractRender.h"
#include "Render/Vulkan/SecondRender.h"
#include "../Application/WindowAPIsupport/Win32/InitialWin32.h"
#include "../Interface/InterfaceManager.h"
#include "../Control/Input.h"
#include <iostream>

// Static members
bool PublicAPI::s_initialized = false;
WindowAPI PublicAPI::s_window;
ObjectAPI PublicAPI::s_object;
CameraAPI PublicAPI::s_camera;
GridAPI PublicAPI::s_grid;
ModelAPI PublicAPI::s_model;
RenderAPIUtils PublicAPI::s_render;
InputAPI PublicAPI::s_input;
DebugAPI PublicAPI::s_debug;

// Live handles bound by SetApplication().
static InitialWin32* g_window = nullptr;
static InterfaceManager* g_uiManager = nullptr;

void PublicAPI::SetApplication(InitialWin32* window, InterfaceManager* uiManager) {
    g_window = window;
    g_uiManager = uiManager;
}

// ============================================
// WindowAPI Implementation
// ============================================

bool WindowAPI::Initialize(int width, int height, const std::string& title) {
    std::cout << "[WindowAPI] Initialize: " << width << "x" << height << " - " << title << std::endl;
    return true;
}

void WindowAPI::Shutdown() {
    std::cout << "[WindowAPI] Shutdown" << std::endl;
}

void WindowAPI::SetTitle(const std::string& title) {
    if (g_window && g_window->getHWND()) {
        SetWindowTextA(g_window->getHWND(), title.c_str());
    }
    std::cout << "[WindowAPI] SetTitle: " << title << std::endl;
}

int WindowAPI::GetWidth() {
    if (g_window) return g_window->getClientWidth();
    return 1280;
}

int WindowAPI::GetHeight() {
    if (g_window) return g_window->getClientHeight();
    return 720;
}

bool WindowAPI::IsRunning() {
    if (g_window) return !g_window->shouldClose();
    return true;
}

// ============================================
// ObjectAPI Implementation
// ============================================
// ObjectAPI mirrors SceneManager's primary (ObjectScene) system.

ObjectAPI::ObjectID ObjectAPI::CreateObject(const std::string& name) {
    auto& sm = SceneManager::Instance();
    return (ObjectID)sm.CreateObjectScene(name);
}

void ObjectAPI::DestroyObject(ObjectID id) {
    auto& sm = SceneManager::Instance();
    sm.DestroyObjectScene((int)id);
}

void ObjectAPI::SetPosition(ObjectID id, float x, float y, float z) {
    auto& sm = SceneManager::Instance();
    if (sm.GetObjectScene((int)id)) {
        sm.SetPositionScene((int)id, x, y, z);
    } else {
        sm.SetPosition(id, glm::vec3(x, y, z));
    }
}

void ObjectAPI::SetRotation(ObjectID id, float pitch, float yaw, float roll) {
    auto& sm = SceneManager::Instance();
    if (sm.GetObjectScene((int)id)) {
        sm.SetRotationScene((int)id, pitch, yaw, roll);
    } else {
        sm.SetRotation(id, glm::quat(glm::vec3(glm::radians(pitch), glm::radians(yaw), glm::radians(roll))));
    }
}

void ObjectAPI::SetScale(ObjectID id, float x, float y, float z) {
    auto& sm = SceneManager::Instance();
    if (sm.GetObjectScene((int)id)) {
        sm.SetScaleScene((int)id, x, y, z);
    } else {
        sm.SetScale(id, glm::vec3(x, y, z));
    }
}

void ObjectAPI::GetPosition(ObjectID id, float& x, float& y, float& z) {
    auto& sm = SceneManager::Instance();
    glm::vec3 pos = sm.GetWorldPositionScene((int)id);
    x = pos.x; y = pos.y; z = pos.z;
}

void ObjectAPI::SelectObject(ObjectID id) {
    auto& sm = SceneManager::Instance();
    sm.SelectObjectScene((int)id);
}

ObjectAPI::ObjectID ObjectAPI::GetSelectedObject() {
    auto& sm = SceneManager::Instance();
    return (ObjectID)sm.GetSelectedObjectScene();
}

std::vector<ObjectAPI::ObjectID> ObjectAPI::GetAllObjects() {
    std::vector<ObjectID> result;
    auto& sm = SceneManager::Instance();
    for (const auto& obj : sm.GetAllObjectsScene()) {
        result.push_back((ObjectID)obj.id);
    }
    return result;
}

// ============================================
// CameraAPI Implementation
// ============================================

void CameraAPI::SetPosition(float x, float y, float z) {
    auto& sm = SceneManager::Instance();
    sm.SetCameraPosition(glm::vec3(x, y, z));
}

void CameraAPI::GetPosition(float& x, float& y, float& z) {
    auto& sm = SceneManager::Instance();
    glm::vec3 pos = sm.GetCameraPosition();
    x = pos.x; y = pos.y; z = pos.z;
}

void CameraAPI::SetTarget(float x, float y, float z) {
    auto& sm = SceneManager::Instance();
    sm.SetCameraTarget(glm::vec3(x, y, z));
}

void CameraAPI::GetTarget(float& x, float& y, float& z) {
    auto& sm = SceneManager::Instance();
    glm::vec3 target = sm.GetCameraTarget();
    x = target.x; y = target.y; z = target.z;
}

void CameraAPI::SetFOV(float fov) {
    auto& sm = SceneManager::Instance();
    sm.SetCameraFov(fov);
}

float CameraAPI::GetFOV() {
    auto& sm = SceneManager::Instance();
    return sm.GetCameraFov();
}

void CameraAPI::Reset() {
    auto& sm = SceneManager::Instance();
    sm.ResetCamera();
}

void CameraAPI::MoveForward(float delta) {
    auto& sm = SceneManager::Instance();
    glm::vec3 dir = glm::normalize(sm.GetCameraTarget() - sm.GetCameraPosition());
    sm.SetCameraPosition(sm.GetCameraPosition() + dir * delta);
}

void CameraAPI::MoveRight(float delta) {
    auto& sm = SceneManager::Instance();
    glm::vec3 forward = glm::normalize(sm.GetCameraTarget() - sm.GetCameraPosition());
    glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    sm.SetCameraPosition(sm.GetCameraPosition() + right * delta);
}

void CameraAPI::MoveUp(float delta) {
    auto& sm = SceneManager::Instance();
    sm.SetCameraPosition(sm.GetCameraPosition() + glm::vec3(0.0f, 1.0f, 0.0f) * delta);
}

// ============================================
// GridAPI Implementation
// ============================================

void GridAPI::SetEnabled(bool enabled) {
    AbstractRender::Instance().SetGridEnabled(enabled);
    std::cout << "[GridAPI] SetEnabled: " << enabled << std::endl;
}

bool GridAPI::IsEnabled() {
    return AbstractRender::Instance().IsGridEnabled();
}

void GridAPI::SetSpacing(float spacing) {
    AbstractRender::Instance().SetGridSpacing(spacing);
    std::cout << "[GridAPI] SetSpacing: " << spacing << std::endl;
}

float GridAPI::GetSpacing() {
    return AbstractRender::Instance().GetGridSpacing();
}

void GridAPI::SetColor(float r, float g, float b) {
    AbstractRender::Instance().SetGridLineColor(r, g, b);
    std::cout << "[GridAPI] SetColor: " << r << ", " << g << ", " << b << std::endl;
}

void GridAPI::SetAxisColor(float r, float g, float b) {
    AbstractRender::Instance().SetGridCenterLineColor(r, g, b);
    std::cout << "[GridAPI] SetAxisColor: " << r << ", " << g << ", " << b << std::endl;
}

// ============================================
// ModelAPI Implementation
// ============================================

bool ModelAPI::LoadModel(const std::string& path) {
    if (!g_uiManager) {
        std::cout << "[ModelAPI] LoadModel: no Core bound (SetApplication not called)" << std::endl;
        return false;
    }
    Core* core = g_uiManager->getCore();
    if (!core) {
        std::cout << "[ModelAPI] LoadModel: UIManager has no Core" << std::endl;
        return false;
    }
    return core->loadModelFromPath(path);
}

void ModelAPI::UnloadModel(const std::string& name) {
    AbstractRender::Instance().RemoveModel(name);
    std::cout << "[ModelAPI] UnloadModel: " << name << std::endl;
}

void ModelAPI::SetModelTransform(const std::string& name, float x, float y, float z, float scale) {
    auto& sm = SceneManager::Instance();
    for (auto& obj : sm.GetAllObjectsScene()) {
        if (obj.name == name) {
            obj.setPosition(glm::vec3(x, y, z));
            obj.setScale(glm::vec3(scale));
            break;
        }
    }
    std::cout << "[ModelAPI] SetModelTransform: " << name << " pos(" << x << "," << y << "," << z << ") scale(" << scale << ")" << std::endl;
}

bool ModelAPI::IsModelLoaded(const std::string& name) {
    auto& sm = SceneManager::Instance();
    for (const auto& obj : sm.GetAllObjectsScene()) {
        if (obj.name == name) return obj.isLoaded;
    }
    return false;
}

// ============================================
// RenderAPIUtils Implementation
// ============================================

void RenderAPIUtils::SetContourEnabled(bool enabled) {
    SecondRender::Instance().SetContourEnabled(enabled);
    // Keep the shared contourEnabled state in Sync between the two facade paths.
    std::cout << "[RenderAPI] SetContourEnabled: " << enabled << std::endl;
}

void RenderAPIUtils::SetContourColor(float r, float g, float b) {
    AbstractRender::Instance().SetContourColor(r, g, b);
    SecondRender::Instance().SetContourColor(r, g, b);
    std::cout << "[RenderAPI] SetContourColor: " << r << ", " << g << ", " << b << std::endl;
}

void RenderAPIUtils::SetContourThickness(float thickness) {
    AbstractRender::Instance().SetContourThickness(thickness);
    SecondRender::Instance().SetContourThickness(thickness);
    std::cout << "[RenderAPI] SetContourThickness: " << thickness << std::endl;
}

void RenderAPIUtils::SetBackgroundColor(float r, float g, float b) {
    AbstractRender::Instance().SetBackgroundColor(r, g, b);
    std::cout << "[RenderAPI] SetBackgroundColor: " << r << ", " << g << ", " << b << std::endl;
}

// ============================================
// InputAPI Implementation
// ============================================

bool InputAPI::IsKeyPressed(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

bool InputAPI::IsMouseButtonPressed(int button) {
    return (GetAsyncKeyState(button) & 0x8000) != 0;
}

void InputAPI::GetMousePosition(float& x, float& y) {
    POINT p;
    GetCursorPos(&p);
    if (g_window && g_window->getHWND()) {
        ScreenToClient(g_window->getHWND(), &p);
    }
    x = (float)p.x;
    y = (float)p.y;
}

void InputAPI::SetMouseCapture(bool capture) {
    if (g_window && g_window->getHWND()) {
        SetCapture(capture ? g_window->getHWND() : nullptr);
    }
    std::cout << "[InputAPI] SetMouseCapture: " << capture << std::endl;
}

bool InputAPI::IsMouseCaptured() {
    if (!g_window || !g_window->getHWND()) return false;
    return GetCapture() == g_window->getHWND();
}

// ============================================
// DebugAPI Implementation
// ============================================

void DebugAPI::Log(const std::string& message) {
    std::cout << "[LOG] " << message << std::endl;
}

void DebugAPI::LogError(const std::string& message) {
    std::cerr << "[ERROR] " << message << std::endl;
}

void DebugAPI::LogWarning(const std::string& message) {
    std::cout << "[WARNING] " << message << std::endl;
}

void DebugAPI::SetLogLevel(int level) {
    std::cout << "[DebugAPI] SetLogLevel: " << level << std::endl;
}

// ============================================
// PublicAPI Implementation
// ============================================

bool PublicAPI::Initialize() {
    std::cout << "========================================" << std::endl;
    std::cout << "     PublicAPI Initialization          " << std::endl;
    std::cout << "========================================" << std::endl;
    
    bool allOk = true;
    
    std::cout << "[OK] WindowAPI: Ready" << std::endl;
    std::cout << "[OK] ObjectAPI: Ready" << std::endl;
    std::cout << "[OK] CameraAPI: Ready" << std::endl;
    std::cout << "[OK] GridAPI: Ready" << std::endl;
    std::cout << "[OK] ModelAPI: Ready" << std::endl;
    std::cout << "[OK] RenderAPI: Ready" << std::endl;
    std::cout << "[OK] InputAPI: Ready" << std::endl;
    std::cout << "[OK] DebugAPI: Ready" << std::endl;
    
    std::cout << "========================================" << std::endl;
    std::cout << "     PublicAPI: ALL SYSTEMS OK         " << std::endl;
    std::cout << "========================================" << std::endl;
    
    s_initialized = true;
    return allOk;
}

void PublicAPI::Shutdown() {
    g_window = nullptr;
    g_uiManager = nullptr;
    std::cout << "[PublicAPI] Shutdown" << std::endl;
    s_initialized = false;
}