/**
 * @file camera.hpp
 * @author andrevbastos (andrev.bastos28@gmail.com)
 * @brief Header file for the Camera class.
 * @details This file defines the Camera class, which manages 3D view and projection 
 *          matrices, handling user input for movement and rotation.
 * @copyright Copyright (c) 2025
 */
#pragma once

#include <optional>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "ifcg/shader/shader.hpp"

namespace ifcg
{
	/**
	 * @enum ProjectionMode
	 * @brief Projection used by the camera.
	 * @details Orthographic maps 1 world unit to 1 pixel (at zoom 1), with the origin at the viewport center and Y up.
	 */
	enum class ProjectionMode {
		Perspective,
		Orthographic
	};

	/**
	 * @class Camera
	 * @brief Represents a 3D camera for navigating the scene.
	 * @details The Camera class computes the view and projection matrices used by OpenGL shaders.
	 *          It supports basic movement (WASD), elevation, and mouse-based look-around.
	 */
	class Camera
	{
	public:
		/**
		 * @brief Destroy the Camera object.
		 */
		~Camera() = default;

		/**
		 * @brief Construct a new Camera object.
		 * @param width Width of the viewport in pixels.
		 * @param height Height of the viewport in pixels.
		 * @param mode Projection used by the camera (default: chosen by the renderer, orthographic in 2D and perspective in 3D).
		 */
		Camera(int width, int height, std::optional<ProjectionMode> mode = std::nullopt);

		/**
		 * @brief Set the projection used when none was given at construction.
		 * @param mode Default projection.
		 */
		void setDefaultProjection(ProjectionMode mode);

		/**
		 * @brief Get the projection in use.
		 * @return ProjectionMode The explicit projection, or the default one.
		 */
		ProjectionMode getProjectionMode() const;

		/**
		 * @brief Update the viewport dimensions. Ignores empty sizes (minimized window).
		 * @param w Width of the viewport in pixels.
		 * @param h Height of the viewport in pixels.
		 */
		void setViewport(int w, int h);

		/**
		 * @brief Set the orthographic zoom (pixels per world unit). Non-positive values are ignored.
		 * @param newZoom The new zoom factor.
		 */
		void setZoom(float newZoom);

		/**
		 * @brief Get the orthographic zoom.
		 * @return float The zoom factor.
		 */
		float getZoom() const;
		
		/**
		 * @brief Update the camera's projection and view matrices and send them to the shader.
		 * @param FOVdeg Field of view in degrees.
		 * @param nearPlane Near clipping plane distance.
		 * @param farPlane Far clipping plane distance.
		 * @param shaderID Shader program ID to update with the camera matrices.
		 */
		void update(float FOVdeg, float nearPlane, float farPlane, GLuint shaderID);

		/**
		 * @brief Process keyboard and mouse input events to control the camera.
		 * @param window Pointer to the GLFW window for capturing input.
		 * @param deltaTime Time elapsed since the previous frame, in seconds.
		 */
		void inputs(GLFWwindow* window, float deltaTime);

		/**
		 * @brief Set the camera's position in 3D space.
		 * @param pos New position vector for the camera.
		 */
		void setPosition(glm::vec3 pos);

		/**
		 * @brief Get the camera's position in 3D space.
		 * @return glm::vec3 The camera's position.
		 */
		glm::vec3 getPosition() const;

		/**
		 * @brief Set the camera's orientation.
		 * @param orient New orientation vector.
		 */
		void setOrientation(glm::vec3 orient);

		/**
		 * @brief Get the camera's orientation.
		 * @return glm::vec3 The camera's orientation.
		 */
		glm::vec3 getOrientation() const;

		/**
		 * @brief Set the camera's up vector.
		 * @param up_vector New up vector.
		 */
		void setUp(glm::vec3 up_vector);

		/**
		 * @brief Get the camera's up vector.
		 * @return glm::vec3 The camera's up vector.
		 */
		glm::vec3 getUp() const;

		/**
		 * @brief Get the camera's projection matrix.
		 * @return glm::mat4 The projection matrix.
		 */
		glm::mat4 getProjectionMatrix();

		/**
		 * @brief Get the camera's view matrix.
		 * @return glm::mat4 The view matrix.
		 */
		glm::mat4 getViewMatrix();
		
		/**
		 * @brief Translate the camera by a specific amount in a given direction.
		 * @param t Scalar amount of translation.
		 * @param pos Direction vector for the translation.
		 */
		void translate(float t, glm::vec3 pos);

		/**
		 * @brief Rotate the camera around a specific axis.
		 * @param angle Angle in radians.
		 * @param axis Axis vector to rotate around.
		 */
		void rotate(float angle, glm::vec3 axis);

		/**
		 * @brief Get the current movement speed of the camera.
		 * @return float The camera's speed.
		 */
		float getSpeed() const;

		/**
		 * @brief Set a new movement speed for the camera.
		 * @param newSpeed The new speed, in world units per second (screen pixels per second in 2D).
		 */
		void setSpeed(float newSpeed);

	private:
		/// Camera position in world space.
		glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
		/// Camera orientation (look-at) vector.
		glm::vec3 orientation = glm::vec3(0.0f, 0.0f, -1.0f);
		/// Camera up vector.
		glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
		
		/// Precomputed projection matrix.
		glm::mat4 projection = glm::mat4(1.0f);
		/// Precomputed view matrix.
		glm::mat4 view = glm::mat4(1.0f);

		/// Flag to handle the first mouse interaction correctly.
		bool firstClick = true;
		
		/// Viewport width.
		int width;
		/// Viewport height.
		int height;
		
		/// Projection explicitly chosen by the user, if any.
		std::optional<ProjectionMode> projectionMode;
		/// Projection used when none was chosen.
		ProjectionMode defaultProjection = ProjectionMode::Perspective;
		/// Pixels per world unit in the orthographic projection.
		float zoom = 1.0f;

		/// 2D controls: WASD pans, Q/E zooms.
		void inputs2D(GLFWwindow* window, float deltaTime);

		/// Movement speed in world units per second (screen pixels per second in 2D).
		float speed = 6.0f;

		/// Mouse sensitivity multiplier.
		float sensitivity = 100.0f;
	};
};