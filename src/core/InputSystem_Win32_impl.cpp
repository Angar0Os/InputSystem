#include "InputSystem_Win32_impl.h"
#include <core/InputSystem.h>

#include <GLFW/glfw3.h>
#pragma comment(lib, "glfw3.lib")

#include <memory>
#include "../utils/Converters.h"

using namespace core;

void InputSystem::Impl::ScrollCallback(GLFWwindow* _window, double _xOffset, double _yOffset)
{
    auto* impl = static_cast<InputSystem::Impl*>(glfwGetWindowUserPointer(_window));
    if(impl)
    {
        impl->scrollDelta.first += _xOffset;
        impl->scrollDelta.second += _yOffset;
    }
}

InputSystem::Impl::Impl(GLFWwindow* _window)
    : window(_window)
{
    glfwSetWindowUserPointer(window, this);
    glfwSetScrollCallback(window, &InputSystem::Impl::ScrollCallback);
}

InputSystem::InputSystem(GLFWwindow* _window)
{
    m_impl = std::make_unique<Impl>(_window);
}

bool core::InputSystem::IsKeyPressed(utils::E_KEYS _key)
{
    return m_impl->KeyPressed[size_t(_key)];
}

bool core::InputSystem::IsKeyHeld(utils::E_KEYS _key)
{
    return m_impl->KeyHeld[size_t(_key)];
}

bool core::InputSystem::IsKeyReleased(utils::E_KEYS _key)
{
    return m_impl->KeyReleased[size_t(_key)];
}

bool core::InputSystem::IsKeyPressed(utils::E_MOUSE_BUTTON _key)
{
    return m_impl->MouseButtonPressed[size_t(_key)];
}

bool core::InputSystem::IsKeyHeld(utils::E_MOUSE_BUTTON _key)
{
    return m_impl->MouseButtonHeld[size_t(_key)];
}

bool core::InputSystem::IsKeyReleased(utils::E_MOUSE_BUTTON _key)
{
    return m_impl->MouseButtonReleased[size_t(_key)];
}

std::pair<double, double> core::InputSystem::GetMousePosition()
{
    return m_impl->mousePosition;
}

std::pair<double, double> core::InputSystem::GetMouseDelta() const
{
    return m_impl->mouseDelta;
}

std::pair<double, double> core::InputSystem::GetScrollDelta() const
{
    return m_impl->scrollDelta;
}

void core::InputSystem::Update()
{
    m_impl->scrollDelta = {0.0, 0.0};

    glfwPollEvents();

    double newX, newY;
    glfwGetCursorPos(m_impl->window, &newX, &newY);
    m_impl->mouseDelta.first = newX - m_impl->mousePosition.first;
    m_impl->mouseDelta.second = newY - m_impl->mousePosition.second;
    m_impl->mousePosition = {newX, newY};

    for(int i = 0; i < size_t(utils::E_KEYS::Count); ++i)
    {
        m_impl->KeyPressed[i] = false;
        m_impl->KeyReleased[i] = false;

        auto glfwKey = utils::ToGLFW(static_cast<utils::E_KEYS>(i));

        if(glfwGetKey(m_impl->window, glfwKey) == GLFW_PRESS)
        {
            m_impl->KeyPressed[i] = !m_impl->KeyHeld[i]; 
            m_impl->KeyHeld[i] = true;
        }
        else if(m_impl->KeyHeld[i])
        {
            m_impl->KeyReleased[i] = true;
            m_impl->KeyHeld[i] = false;
        }
    }

    for(int i = 0; i < size_t(utils::E_MOUSE_BUTTON::Count); ++i)
    {
        m_impl->MouseButtonPressed[i] = false;
        m_impl->MouseButtonReleased[i] = false;

        auto glfwBtn = utils::ToGLFW(static_cast<utils::E_MOUSE_BUTTON>(i));

        if(glfwGetMouseButton(m_impl->window, glfwBtn) == GLFW_PRESS)
        {
            m_impl->MouseButtonPressed[i] = !m_impl->MouseButtonHeld[i];
            m_impl->MouseButtonHeld[i] = true;
        }
        else if(m_impl->MouseButtonHeld[i])
        {
            m_impl->MouseButtonReleased[i] = true;
            m_impl->MouseButtonHeld[i] = false;
        }
    }
}

InputSystem::Impl& InputSystem::GetImpl() const
{
    return *m_impl;
}

InputSystem::~InputSystem() = default;