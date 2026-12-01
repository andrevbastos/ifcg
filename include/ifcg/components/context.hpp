/**
 * @file context.hpp
 * @author andrevbastos (andrev.bastos28@gmail.com)
 * @brief Context management for the IFCG library.
 * @details This file declares the Context class responsible for managing the rendering context.
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <atomic>
#include <stdexcept>

namespace ifcg
{
	/**
	 * @class Context
	 * @brief Class responsible for managing the rendering context.
	 */
	class Context
	{
	public:
		/**
		 * @brief Initialize the rendering context.
		 */
		Context();
		/**
		 * @brief Poll for and process events from GLFW.
		 */
		void pollEvents();
        /**
         * @brief Get the time since GLFW was initialized.
         * @return double The time in seconds.
         */
        double getTime();
        /**
         * @brief Terminate the context and clean up GLFW resources.
         */
        void terminate();

        /**
         * @brief Load the OpenGL function pointers using GLAD.
         */
        void loadGlad();

        /**
         * @brief Whether the OpenGL context exists.
         * @details Set by Window. GL resources must not call glDelete* when this is false:
         *          the driver already released them along with the context.
         */
        inline static std::atomic<bool> alive = false;
	};
};
