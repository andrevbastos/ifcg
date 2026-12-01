#include "ifcg/graphics/view/camera.hpp"

namespace ifcg
{
	namespace
	{
		// World units per second.
		constexpr float defaultPerspectiveSpeed = 6.0f;
		// Screen pixels per second.
		constexpr float defaultOrthographicSpeed = 300.0f;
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
		return speed.value_or(getProjectionMode() == ProjectionMode::Orthographic ? defaultOrthographicSpeed : defaultPerspectiveSpeed);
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