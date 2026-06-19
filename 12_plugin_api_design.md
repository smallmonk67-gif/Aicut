# Plugin API Design

To support third-party effects, transitions, and export targets without compromising the privacy-first, offline nature of Aicut, a Sandboxed Plugin API is implemented.

## Architecture
- **Language**: Plugins are written in C++ (compiled to WebAssembly) or Lua.
- **Execution**: Run in a secure sandboxed environment (Wasmtime for WASM, Sandboxed Lua environment).
- **Communication**: Shared memory buffers for video frames, MessagePack for IPC control signals.

## Plugin Types
1. **Video Effect Plugins**: Receive a Vulkan Texture / RGB buffer, output a modified buffer.
2. **Transition Plugins**: Receive two buffers (Clip A out, Clip B in) and a normalized time `t` (0.0 to 1.0).
3. **Export Plugins**: Register custom export presets (e.g., "Export to PeerTube").
4. **AI Models**: Standardized ONNX models dropped into an `~/.local/share/aicut/models/` folder automatically register via the AI Service Layer, bypassing WASM for performance.

## Permission Model
Plugins must declare permissions in their `manifest.json`.
- `network`: Denied by default. Requires explicit user consent per plugin.
- `filesystem`: Denied by default. Plugins only have access to their own temporary `tmpfs` directory.
- `gpu`: Allowed. Plugins can submit Vulkan compute shaders via the Aicut API.

## API Endpoints (C++ / Lua)
```cpp
// Example Effect Plugin Interface
class IAicutEffect {
public:
    virtual void Initialize(const AicutContext* ctx) = 0;
    virtual void ProcessFrame(AicutFrame* input, AicutFrame* output, const AicutParams* params) = 0;
    virtual AicutUIParameters GetUI() = 0; // Exposes sliders to the Adjustments panel
};
```
