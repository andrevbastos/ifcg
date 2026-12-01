#include "ifcg/ifcg.hpp"

#include <stdexcept>

namespace ifcg
{
    void framebuffer_size_callback(GLFWwindow* window, int width, int height);

    void key_callback(GLFWwindow* /*window*/, int key, int /*scancode*/, int action, int /*mods*/) {
        Engine::getInputHandler().handleKeyEvent(key, action);
    }

    std::unique_ptr<Engine> Engine::_instance = nullptr;
    double Engine::_frameTimeTarget = 0.0;
    std::thread::id Engine::_mainThreadId;
    std::queue<std::function<void()>> Engine::_mainThreadQueue;
    std::mutex Engine::_mainThreadQueueMutex;

    std::unique_ptr<Context> Engine::_context = nullptr;
    std::unique_ptr<Window> Engine::_window = nullptr;
    std::unique_ptr<Renderer> Engine::_renderer = nullptr;
    std::unique_ptr<Keys> Engine::_keys = nullptr;
    std::unique_ptr<TaskMaster> Engine::_taskMaster = nullptr;

    Engine::Engine(unsigned int w, unsigned int h, const char* title) {
        _context = std::make_unique<Context>();   
        _window = std::make_unique<Window>(w, h, title);
        _renderer = std::make_unique<Renderer>(*_window);
        _keys = std::make_unique<Keys>(*_window);
        _taskMaster = std::make_unique<TaskMaster>();

        glfwSetKeyCallback(_window->getGLFWwindow(), key_callback);

        _keys->addKeyCallback(Key::ESCAPE, KeyAction::RELEASE, []() {
            glfwSetWindowShouldClose(_window->getGLFWwindow(), true);
        });
    };

    Engine::~Engine() {
        _taskMaster.reset();
        _keys.reset();
        _renderer.reset();
        _window.reset();
        if (_context) {
            _context->terminate();
            _context.reset();
        }
    };

    void Engine::init(unsigned int w, unsigned int h, const char* title) {
        if (_instance == nullptr)
        {
            _mainThreadId = std::this_thread::get_id();
            _instance = std::unique_ptr<Engine>(new Engine(w, h, title));
        }
    };

    void Engine::setup2D() {
        _renderer->reset();
        _renderer->setup2D();
    };

    void Engine::setup2D(const std::string& vertexPath, const std::string& fragmentPath) {
        _renderer->reset();
        _renderer->setup2D(vertexPath, fragmentPath);
    };
		
    void Engine::setup3D() {
        _renderer->reset();
        _renderer->setup3D();
    };

    void Engine::setup3D(const std::string& vertexPath, const std::string& fragmentPath) {
        _renderer->reset();
        _renderer->setup3D(vertexPath, fragmentPath);
    };

    Context& Engine::getContext() { 
        return *_context; 
    };

    Window& Engine::getWindow() { 
        return *_window; 
    };


    Keys& Engine::getInputHandler() {
        return *_keys;
    };

    Renderer& Engine::getRenderer() { 
        return *_renderer; 
    };

    bool Engine::isRunning() {
        return !_window->shouldClose();
    }

    void Engine::pollEvents() {
        _context->pollEvents();
    }

    void Engine::releaseContext() {
        glfwMakeContextCurrent(nullptr);
    }

    void Engine::setFramesPerSecond(int fps) {
        if (fps > 0) {
            _frameTimeTarget = 1.0 / static_cast<double>(fps);
        } else {
            _frameTimeTarget = 0.0;
        }
    }

    bool Engine::isMainThread() {
        return std::this_thread::get_id() == _mainThreadId;
    }

    TaskMaster& Engine::getTaskMaster() {
        if (!_taskMaster) {
            _taskMaster = std::make_unique<TaskMaster>();
        }
        return *_taskMaster;
    }

    void Engine::processMainThreadTasks() {
        std::queue<std::function<void()>> tasks;

        {
            std::lock_guard<std::mutex> lock(_mainThreadQueueMutex);
            std::swap(tasks, _mainThreadQueue);
        }

        while (!tasks.empty()) {
            tasks.front()();
            tasks.pop();
        }
    }

    void Engine::loop(LoopConfig config) {
        if (!isMainThread()) {
            throw std::runtime_error("Engine::loop must run on the main/render thread.");
        }

        while (!_window->shouldClose())
        {
            processMainThreadTasks();

            config.beforeInputs();

            _context->pollEvents();
            _keys->processInput();
            
            config.afterInputs();
            
            _renderer->clearBuffer(1.0f, 1.0f, 1.0f, 1.0f);
            
            processMainThreadTasks();
            config.loopBody();

            _renderer->getCamera().inputs(_window->getGLFWwindow());
            _renderer->render();
            _renderer->swapBuffer();
            
            config.afterRender();

            double startTime = glfwGetTime();
            if (_frameTimeTarget > 0.0)
            {
                double endTime = glfwGetTime();
                double frameDuration = endTime - startTime;
                if (frameDuration < _frameTimeTarget)
                {
                    int sleepTimeMs = static_cast<int>((_frameTimeTarget - frameDuration) * 1000.0);
                    if (sleepTimeMs > 0)
                    {
                        std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimeMs));
                    }
                }
            }
        }
        config.onExit();
    }

    void Engine::loopP(std::stop_token st, LoopConfig config) {
        glfwMakeContextCurrent(_window->getGLFWwindow());

        while (!_window->shouldClose() && !st.stop_requested())
        {
            config.beforeInputs();

            _keys->processInput();
            
            config.afterInputs();
            _renderer->clearBuffer(1.0f, 1.0f, 1.0f, 1.0f);
            config.loopBody();
            _renderer->getCamera().inputs(_window->getGLFWwindow());
            _renderer->render();
            _renderer->swapBuffer();
            config.afterRender();

            double startTime = glfwGetTime();
            if (_frameTimeTarget > 0.0)
            {
                double endTime = glfwGetTime();
                double frameDuration = endTime - startTime;
                if (frameDuration < _frameTimeTarget)
                {
                    int sleepTimeMs = static_cast<int>((_frameTimeTarget - frameDuration) * 1000.0);
                    if (sleepTimeMs > 0)
                    {
                        std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimeMs));
                    }
                }
            }
        }
        config.onExit();
    }

    void Engine::terminate() {
        _taskMaster.reset();
        _keys.reset();

        // Pending tasks may hold meshes, so they must die while the context is alive.
        {
            std::queue<std::function<void()>> pending;
            {
                std::lock_guard<std::mutex> lock(_mainThreadQueueMutex);
                std::swap(_mainThreadQueue, pending);
            }
        }

        _renderer.reset();
        _window.reset();

        if (_context) {
            _context->terminate();
            _context.reset();
        }

        _instance.reset();
    }
}