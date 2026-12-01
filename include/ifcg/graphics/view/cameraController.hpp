/**
 * @file cameraController.hpp
 * @author andrevbastos (andrev.bastos28@gmail.com)
 * @brief Camera controllers: functions that move the camera according to user input.
 * @copyright Copyright (c) 2026
 */
#pragma once

#include <functional>

#include "ifcg/graphics/view/camera.hpp"

namespace ifcg
{
	/**
	 * @brief Function called once per frame with the active camera, the window and the delta time in seconds.
	 */
	using CameraController = std::function<void(Camera&, GLFWwindow*, float)>;

	/**
	 * @struct Camera2DBindsConfig
	 * @brief Settings of the default 2D camera controls. The movement speed belongs to the camera (Camera::setSpeed).
	 */
	struct Camera2DBindsConfig
	{
		/// Q/E zoom factor after one second.
		float zoomPerSecond = 3.281f;
		/// Smallest zoom reachable with the controls.
		float minZoom = 0.05f;
		/// Largest zoom reachable with the controls.
		float maxZoom = 50.0f;
	};

	/**
	 * @struct Camera3DBindsConfig
	 * @brief Settings of the default 3D camera controls. The movement speed belongs to the camera (Camera::setSpeed).
	 */
	struct Camera3DBindsConfig
	{
		/// Mouse look, in degrees per unit of cursor movement.
		float sensitivity = 0.125f;
		/// Q/E rotation, in degrees per second.
		float turnSpeed = 60.0f;
		/// Vertical look limit, in degrees. Keep it below 90.
		float maxPitch = 89.0f;
		/// Speed multiplier while left Shift is held.
		float sprintMultiplier = 3.0f;
	};

	/**
	 * @brief Create the default 2D controller: WASD or middle mouse drag pans, Q/E zooms.
	 */
	CameraController makeDefaultCamera2DController(Camera2DBindsConfig config = {});

	/**
	 * @brief Create the default 3D controller: WASD moves, Space/Ctrl changes height, Shift sprints, Q/E turns, left mouse drag looks around.
	 * @details Restores the cursor mode when the drag ends or when the controller is destroyed.
	 */
	CameraController makeDefaultCamera3DController(Camera3DBindsConfig config = {});
}
