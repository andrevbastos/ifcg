/**
 * @author andrevbastos (andrev.bastos28@gmail.com)
 * @brief Renderer component for the IFCG library.
 * @details This file declares the Renderer class responsible for rendering 2D and 3D graphics.
 * @version 0.1
 * @date 2025-09-14
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <string>
#include <functional>
#include <utility>
#include <vector>
#include <algorithm>
#include <iostream>

#include "ifcg/components/window.hpp"
#include "ifcg/common/meshBase.hpp"
#include "ifcg/graphics/view/camera.hpp"
#include "ifcg/graphics/view/cameraController.hpp"
#include "ifcg/shader/shader.hpp"

namespace ifcg
{
	/**
	 * @class Renderer
	 * @brief Class responsible for rendering graphics.
	 */
	class Renderer
	{
	public:
		/**
		 * @brief Construct a new Renderer object.
		 * @param win Reference to the associated Window object.
		 */
        Renderer(Window& win);

		/**
		 * @brief Setup the 2D rendering environment.
		 */
		void setup2D();
		/**
		 * @brief Setup the 2D rendering environment with custom shaders.
		 * @param vertexPath Path to the vertex shader source file (absolute, or relative to the working directory).
		 * @param fragmentPath Path to the fragment shader source file (absolute, or relative to the working directory).
		 */
		void setup2D(const std::string& vertexPath, const std::string& fragmentPath);
		/**
		 * @brief Setup the 3D rendering environment.
		 */
		void setup3D();
		/**
		 * @brief Setup the 3D rendering environment with custom shaders.
		 * @param vertexPath Path to the vertex shader source file (absolute, or relative to the working directory).
		 * @param fragmentPath Path to the fragment shader source file (absolute, or relative to the working directory).
		 */
		void setup3D(const std::string& vertexPath, const std::string& fragmentPath);

        /**
		 * @brief Adds a mesh to the render queue.
		 * @param mesh Pointer to the mesh to be added.
		 */
		void addMesh(std::shared_ptr<MeshBase> mesh);
		/**
		 * @brief Removes a mesh from the render queue.
		 * @param mesh Pointer to the mesh to be removed.
		 */
		void removeMesh(std::shared_ptr<MeshBase> mesh);

		/**
         * @brief Clear the color and depth buffers with the given color.
         * @param r Red component (0.0f to 1.0f).
         * @param g Green component (0.0f to 1.0f).
         * @param b Blue component (0.0f to 1.0f).
         * @param a Alpha component (0.0f to 1.0f). Default is 1.0f.
         */
        void clearBuffer(float r, float g, float b, float a = 1.0f);
        /**
         * @brief Swap the front and back buffers of the current window.
         */
        void swapBuffer();
		/**
		 * @brief Render all meshes in the render queue.
		 */
		void render();
		/**
		 * @brief Clear the render queue and reset the renderer state.
		 */
		void reset();

		/**
		 * @brief Get the OpenGL shader program ID.
		 * @return unsigned int Shader program ID.
		 */
		unsigned int getShaderID() const;
		/**
		 * @brief Set the active shader program.
		 * @param shader Pointer to the Shader object.
		 */
		void setShader(std::shared_ptr<Shader> shader);
		
		/**
		 * @brief Set the active camera. Without an explicit projection, it uses orthographic in 2D and perspective in 3D.
		 * @param cam Pointer to the Camera object.
		 */
		void setCamera(std::shared_ptr<Camera> cam);

		/**
		 * @brief Get the active camera for 3D rendering.
		 * @return Pointer to the Camera object.
		 */
		Camera& getCamera() const;

		/**
		 * @brief Set the function that controls the camera, replacing the current one.
		 * @details No controller is set by default, and setup2D/setup3D remove the current one: call this after them.
		 * @param controller The new controller. Pass an empty one ({}) to disable camera controls.
		 */
		void setCameraController(CameraController controller);

		/**
		 * @brief Use the default 2D camera controls: WASD or middle mouse drag pans, Q/E zooms.
		 * @param config Settings of the controls.
		 */
		void setDefaultCamera2DBinds(Camera2DBindsConfig config = {});

		/**
		 * @brief Use the default 3D camera controls: WASD moves, Space/Ctrl changes height, Shift sprints, Q/E turns, left mouse drag looks around.
		 * @param config Settings of the controls.
		 */
		void setDefaultCamera3DBinds(Camera3DBindsConfig config = {});

		/**
		 * @brief Run the camera controller, if there is one and a camera is active. Called each frame by the engine.
		 * @param deltaTime Time elapsed since the previous frame, in seconds.
		 */
		void updateCamera(float deltaTime);

		/**
		 * @brief Set the field of view for the perspective projection.
		 * @param fov The field of view in degrees.
		 */
		void setFOV(float fov) { _fov = fov; }

		/**
		 * @brief Set the near clipping plane distance.
		 * @param nearPlane The distance to the near clipping plane.
		 */
		void setNearPlane(float nearPlane) { _nearPlane = nearPlane; }

		/**
		 * @brief Set the far clipping plane distance.
		 * @param farPlane The distance to the far clipping plane.
		 */
		void setFarPlane(float farPlane) { _farPlane = farPlane; }

	private:
        /**
		 * @brief Render queue holding all meshes to be drawn each frame.
		 * @details Meshes can be added or removed from this queue using addMesh and removeMesh methods.
		 */
		std::vector<std::shared_ptr<MeshBase>> _renderQueue;
		
        // Pointer to the current shader program.
		std::shared_ptr<Shader> _shader;
        // Pointer to the active camera for 3D rendering.
        std::shared_ptr<Camera> _camera;
		// Controls the active camera each frame (optional).
		CameraController _cameraController;
        // Pointer to the associated window for rendering context.    
        Window& _window;

		// Projection of cameras that don't choose one, defined by setup2D/setup3D.
		ProjectionMode _defaultProjection = ProjectionMode::Perspective;

		float _fov = 60.0f;
		float _nearPlane = 0.1f;
		float _farPlane = 100.0f;
    };
};
