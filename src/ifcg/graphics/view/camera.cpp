#include "ifcg/graphics/view/camera.hpp"

#include <cmath>

namespace ifcg
{
	namespace
	{
		// Vertical look limit, in radians.
		constexpr float maxPitch = 1.0f;
		// Q/E rotation in 3D, in radians per second.
		constexpr float turnSpeed = glm::radians(60.0f);
		// Q/E zoom factor in 2D after one second (2% per frame at 60 FPS).
		constexpr float zoomPerSecond = 3.281f;
	}

	Camera::Camera(int w, int h, std::optional<ProjectionMode> mode)
		: width(w), height(h), projectionMode(mode) {}

	void Camera::setDefaultProjection(ProjectionMode mode)
	{
		defaultProjection = mode;
	}

	ProjectionMode Camera::getProjectionMode() const
	{
		return projectionMode.value_or(defaultProjection);
	}

	void Camera::setViewport(int w, int h)
	{
		if (w <= 0 || h <= 0) return;

		width = w;
		height = h;
	}

	void Camera::setZoom(float newZoom)
	{
		if (newZoom > 0.0f) zoom = newZoom;
	}

	float Camera::getZoom() const
	{
		return zoom;
	}

	void Camera::update(float FOVdeg, float nearPlane, float farPlane, GLuint shaderID)
	{	
		view = glm::lookAt(position, position + orientation, up);

		if (getProjectionMode() == ProjectionMode::Orthographic) {
			// Integer division keeps the origin on a pixel boundary for odd viewport sizes.
			float left = -static_cast<float>(width / 2);
			float bottom = -static_cast<float>(height / 2);
			projection = glm::ortho(left / zoom, (left + width) / zoom, bottom / zoom, (bottom + height) / zoom, nearPlane, farPlane);
		} else {
			projection = glm::perspective(glm::radians(FOVdeg), (float)width / height, nearPlane, farPlane);
		}

		glUniformMatrix4fv(
			glGetUniformLocation(shaderID, "projection"),
			1,
			GL_FALSE,
			glm::value_ptr(projection)
		);
		glUniformMatrix4fv(
			glGetUniformLocation(shaderID, "view"),
			1,
			GL_FALSE,
			glm::value_ptr(view)
		);
	}

	void Camera::inputs2D(GLFWwindow* window, float deltaTime)
	{
		const float step = speed * deltaTime / zoom;
		const float zoomFactor = std::pow(zoomPerSecond, deltaTime);

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) position.y += step;
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) position.y -= step;
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) position.x += step;
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) position.x -= step;
		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) setZoom(zoom * zoomFactor);
		if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) setZoom(zoom / zoomFactor);
	}

	void Camera::inputs(GLFWwindow* window, float deltaTime)
	{
		if (getProjectionMode() == ProjectionMode::Orthographic) {
			inputs2D(window, deltaTime);
			return;
		}

		const float step = speed * deltaTime;
		const float turn = turnSpeed * deltaTime;

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		{
			translate(step, orientation);
		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		{
			translate(step, -glm::normalize(glm::cross(orientation, up)));
		}
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		{
			translate(step, -orientation);
		}
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		{
			translate(step, glm::normalize(glm::cross(orientation, up)));
		}
		if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
		{
			translate(step, up);
		}
		if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
		{
			translate(step, -up);
		}
		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
		{
			translate(step, glm::normalize(glm::cross(orientation, up)));
			rotate(turn, up);
		}
		if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
		{
			translate(step, -glm::normalize(glm::cross(orientation, up)));
			rotate(-turn, up);
		}

		if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
		{
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

			if (firstClick)
			{
				glfwSetCursorPos(window, (width / 2), (height / 2));
				firstClick = false;
			}

			double mouseX;
			double mouseY;
			glfwGetCursorPos(window, &mouseX, &mouseY);

			float xoffset = sensitivity * (float)(mouseY - (height / 2)) / height;
			float yoffset = sensitivity * (float)(mouseX - (width / 2)) / width;

			// The pitch is derived from the orientation, so the two can never diverge.
			const float pitch = std::asin(glm::clamp(glm::dot(glm::normalize(orientation), glm::normalize(up)), -1.0f, 1.0f));
			const float newPitch = glm::clamp(pitch + glm::radians(-xoffset), -maxPitch, maxPitch);
			const glm::vec3 right = glm::cross(orientation, up);

			if (xoffset != 0.0f && glm::length(right) > 1e-6f) {
				rotate(newPitch - pitch, glm::normalize(right));
			}

			rotate(glm::radians(-yoffset), up);

			glfwSetCursorPos(window, (width / 2), (height / 2));
		} else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
		{
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
			firstClick = true;
		}
	};

	void Camera::setPosition(glm::vec3 pos)
	{
		position = pos;
	};

	glm::vec3 Camera::getPosition() const
	{
		return position;
	};

	void Camera::setOrientation(glm::vec3 orient)
	{
		orientation = orient;
	};

	glm::vec3 Camera::getOrientation() const
	{
		return orientation;
	};

	void Camera::setUp(glm::vec3 up_vector)
	{
		up = up_vector;
	};

	glm::vec3 Camera::getUp() const
	{
		return up;
	};

	void Camera::translate(float amount, glm::vec3 target)
	{
		position += amount * target;
	};

	void Camera::rotate(float angle, glm::vec3 axis)
	{
		orientation = glm::rotate(orientation, angle, axis);
	};

	void Camera::setSpeed(float newSpeed) 
	{ 
		speed = newSpeed; 
	}
	
	float Camera::getSpeed() const 
	{ 
		return speed; 
	}

	glm::mat4 Camera::getProjectionMatrix()
	{
		return projection;
	};

	glm::mat4 Camera::getViewMatrix()
	{
		return view;
	};
}