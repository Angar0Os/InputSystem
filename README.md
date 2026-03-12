# InputSystem

A lightweight C++ input system for Windows, built on **GLFW** and **XInput**.  
It abstracts keyboard, mouse, and Xbox controller input behind a clean, named-action API with context stacking and analog axis support.

---

## Features

- **Unified input API** — keyboard, mouse buttons, and Xbox controller through the same interface
- **Named actions** — bind inputs to string identifiers instead of scattering raw key checks across your codebase
- **Context system** — organize actions into named contexts (e.g. `"Gameplay"`, `"UI"`) and push/pop them at runtime
- **Multiple binding modes**
  - `E_SINGLE` — any one key triggers the action independently
  - `E_COMBO` — all keys must be held simultaneously
  - `E_AXIS` — inputs map to a `[-1..1]` float value (e.g. WASD movement)
- **Key states** — pressed (this frame), held, or released per action
- **Callbacks or polling** — attach `std::function` callbacks, or query `IsTriggered()` / `GetValue()` directly
- **Analog controller support** — left/right sticks, triggers exposed as normalized floats with deadzone applied
- **Digital trigger buttons** — `KEY_LEFT_TRIGGER` / `KEY_RIGHT_TRIGGER` usable as regular buttons with a threshold

---

## Dependencies

| Library | Role |
|---|---|
| [GLFW 3](https://www.glfw.org/) | Window & keyboard/mouse input |
| [XInput](https://learn.microsoft.com/en-us/windows/win32/xinput/getting-started-with-xinput) | Xbox controller input (Windows SDK) |

---

## Quick start

```cpp
// Create the systems
core::InputSystem  input(window);
core::InputMapper  mapper;

// Define a context
mapper.SetContext("Gameplay");

// Simple key binding
mapper.Action("Jump") = utils::E_KEYS::KEY_SPACE;

// Axis binding (horizontal movement)
mapper.Action("MoveX") = std::vector<std::pair<KEY_OR_MOUSE, float>>{
    { utils::E_KEYS::KEY_A, -1.0f },
    { utils::E_KEYS::KEY_D, +1.0f }
};

// Callback
mapper.Action("Jump") = std::function<void()>([]{ /* jump logic */ });

// Activate the context
mapper.PushContext("Gameplay");

// Game loop
while(!glfwWindowShouldClose(window))
{
    input.Update();
    mapper.Update(input);

    if(mapper.Action("Jump").IsTriggered()) { /* ... */ }
    float moveX = mapper.Action("MoveX").GetValue();
}
```

---

## Planned evolutions

- [ ] **`E_SEQUENCE` mode** — trigger action on ordered key sequence (e.g. fighting game inputs)
- [ ] **Rebinding at runtime** — save/load bindings from JSON or INI
- [ ] **Action priority** — higher-priority contexts can consume inputs and block lower ones

---

## License

MIT