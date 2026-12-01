#include "ifcg/graphics/view/cameraController.hpp"

#include <algorithm>
#include <cmath>
#include <memory>

namespace ifcg
{
	namespace
	{
		bool pressed(GLFWwindow* window, int key)
		{
			return glfwGetKey(window, key) == GLFW_PRESS;
		}

		// Normalizes the vector, keeping null ones (no movement) as they are.
		glm::vec3 direction(glm::vec3 v)
		{
			const float length = glm::length(v);
			return length > 1e-6f ? v / length : glm::vec3(0.0f);
		}

		// Cursor movement between frames while a mouse button is held.
		struct MouseDrag
		{
			bool active = false;
			glm::dvec2 last = glm::dvec2(0.0);

			void begin(GLFWwindow* window)
			{
				active = true;
				glfwGetCursorPos(window, &last.x, &last.y);
			}

			glm::vec2 delta(GLFWwindow* window)
			{
				glm::dvec2 current;
				glfwGetCursorPos(window, &current.x, &current.y);
				const glm::vec2 moved(current - last);
				last = current;
				return moved;
			}
		};

		// Left mouse drag. Restores the cursor on destruction, even if removed mid-drag.
		struct MouseLook
		{
			GLFWwindow* window = nullptr;
			int previousCursorMode = GLFW_CURSOR_NORMAL;
			MouseDrag drag;

			MouseLook() = default;
			MouseLook(const MouseLook&) = delete;
			MouseLook& operator=(const MouseLook&) = delete;
			~MouseLook() { end(); }

			void begin(GLFWwindow* win)
			{
				window = win;
				previousCursorMode = glfwGetInputMode(win, GLFW_CURSOR);
				glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
				drag.begin(win);
			}

			void end()
			{
				if (!window) return;
				glfwSetInputMode(window, GLFW_CURSOR, previousCursorMode);
				window = nullptr;
				drag.active = false;
			}
		};

		void controls2D(Camera& camera, GLFWwindow* window, float deltaTime, const Camera2DBindsConfig& config, MouseDrag& pan)
		{
			glm::vec3 move(0.0f);
			if (pressed(window, GLFW_KEY_W)) move.y += 1.0f;
			if (pressed(window, GLFW_KEY_S)) move.y -= 1.0f;
			if (pressed(window, GLFW_KEY_D)) move.x += 1.0f;
			if (pressed(window, GLFW_KEY_A)) move.x -= 1.0f;
			camera.translate(camera.getSpeed() * deltaTime / camera.getZoom(), direction(move));

			if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_MIDDLE) != GLFW_PRESS)
			{
				pan.active = false;
			}
			else if (!pan.active)
			{
				pan.begin(window);
			}
			else
			{
				// The cursor moves in window coordinates, which may differ from pixels (HiDPI).
				int windowWidth, windowHeight, width, height;
				glfwGetWindowSize(window, &windowWidth, &windowHeight);
				glfwGetFramebufferSize(window, &width, &height);

				if (windowWidth > 0 && windowHeight > 0)
				{
					const glm::vec2 moved = pan.delta(window) * glm::vec2((float)width / windowWidth, (float)height / windowHeight);
					camera.translate(1.0f / camera.getZoom(), glm::vec3(-moved.x, moved.y, 0.0f));
				}
			}

			// A zoom set by code outside the limits is kept until a key brings it back.
			const float factor = std::pow(config.zoomPerSecond, deltaTime);
			const float zoom = camera.getZoom();
			if (pressed(window, GLFW_KEY_E)) camera.setZoom(std::max(zoom, std::min(zoom * factor, config.maxZoom)));
			if (pressed(window, GLFW_KEY_Q)) camera.setZoom(std::min(camera.getZoom(), std::max(camera.getZoom() / factor, config.minZoom)));
		}

		void controls3D(Camera& camera, GLFWwindow* window, float deltaTime, const Camera3DBindsConfig& config, MouseLook& look)
		{
			const glm::vec3 up = direction(camera.getUp());
			const glm::vec3 forward = direction(camera.getOrientation());
			const glm::vec3 right = direction(glm::cross(forward, up));

			glm::vec3 move(0.0f);
			if (pressed(window, GLFW_KEY_W)) move += forward;
			if (pressed(window, GLFW_KEY_S)) move -= forward;
			if (pressed(window, GLFW_KEY_D)) move += right;
			if (pressed(window, GLFW_KEY_A)) move -= right;
			if (pressed(window, GLFW_KEY_SPACE)) move += up;
			if (pressed(window, GLFW_KEY_LEFT_CONTROL)) move -= up;

			float step = camera.getSpeed() * deltaTime;
			if (pressed(window, GLFW_KEY_LEFT_SHIFT)) step *= config.sprintMultiplier;
			camera.translate(step, direction(move));

			const float turn = glm::radians(config.turnSpeed) * deltaTime;
			if (pressed(window, GLFW_KEY_E)) camera.rotate(-turn, up);
			if (pressed(window, GLFW_KEY_Q)) camera.rotate(turn, up);

			if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) != GLFW_PRESS)
			{
				look.end();
				return;
			}

			if (!look.drag.active)
			{
				look.begin(window);
				return;
			}

			const glm::vec2 angles = glm::radians(look.drag.delta(window) * config.sensitivity);

			// The pitch is derived from the orientation, so the two can never diverge.
			const glm::vec3 orientation = direction(camera.getOrientation());
			const float maxPitch = glm::radians(config.maxPitch);
			const float pitch = std::asin(glm::clamp(glm::dot(orientation, up), -1.0f, 1.0f));
			const float newPitch = glm::clamp(pitch - angles.y, -maxPitch, maxPitch);
			const glm::vec3 pitchAxis = direction(glm::cross(orientation, up));

			if (angles.y != 0.0f && pitchAxis != glm::vec3(0.0f)) {
				camera.rotate(newPitch - pitch, pitchAxis);
			}

			camera.rotate(-angles.x, up);
		}
	}

	// The drag state is shared because std::function copies must refer to the same drag.
	CameraController makeDefaultCamera2DController(Camera2DBindsConfig config)
	{
		return [config, pan = std::make_shared<MouseDrag>()](Camera& camera, GLFWwindow* window, float deltaTime) {
			controls2D(camera, window, deltaTime, config, *pan);
		};
	}

	CameraController makeDefaultCamera3DController(Camera3DBindsConfig config)
	{
		return [config, look = std::make_shared<MouseLook>()](Camera& camera, GLFWwindow* window, float deltaTime) {
			controls3D(camera, window, deltaTime, config, *look);
		};
	}
}
