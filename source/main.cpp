#include <cstdint>
#include <climits>

#include <iostream>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>

#include "graphics_internal.hpp"
#include "application.hpp"
#include "octahedron.hpp"
#include "pipeline.hpp"
#include "uniforms.hpp"

namespace {

constexpr int32_t default_window_width = 1280;
constexpr int32_t default_window_height = 720;

constexpr char default_window_title[] = "Vulkan Starter App";

GLFWwindow* glfw_window;

} // namespace

int main() {
	int status = EXIT_SUCCESS;

	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW\n";
		return EXIT_FAILURE;
	}

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

	glfw_window = glfwCreateWindow(default_window_width, default_window_height,
	                               default_window_title, nullptr, nullptr);
	if (glfw_window == nullptr) {
		status = EXIT_FAILURE;
		goto err_null_window;
	}

	glfwSetFramebufferSizeCallback(glfw_window, [](GLFWwindow*, int width, int height){
		if (width == 0 || height == 0) {
			return;
		}

		graphics::internal::resize(width, height);
	});

	if (ImGui::CreateContext() == nullptr) {
		std::cerr << "Failed to create ImGUI context\n";
		status = EXIT_FAILURE;
		goto err_imgui_init;
	}

	if (!ImGui_ImplGlfw_InitForVulkan(glfw_window, true)) {
		std::cerr << "Failed to initialize ImGUI GLFW backend for Vulkan renderer\n";
		status = EXIT_FAILURE;
		goto err_imgui_glfw_init;
	}

	if (!graphics::internal::initialize(glfw_window)) {
		std::cerr << "Failed to initialize graphics\n";
		status = EXIT_FAILURE;
		goto err_graphics_init;
	}

	if (!octahedron::createBuffers(graphics::internal::context.allocator)) {
		std::cerr << "Failed to create octahedron buffers\n";
		status = EXIT_FAILURE;
		goto err_octahedron_buffers;
	}

	if (!uniforms::create(graphics::internal::context.allocator)) {
		std::cerr << "Failed to create uniforms\n";
		status = EXIT_FAILURE;
		goto err_uniforms;
	}

	if (!pipeline::create(graphics::internal::context.render_pass)) {
		std::cerr << "Failed to create pipeline\n";
		status = EXIT_FAILURE;
		goto err_pipeline;
	}

	if (!application::initialize()) {
		std::cerr << "Failed to initialize application\n";
		status = EXIT_FAILURE;
		goto err_application;
	}

	while (!glfwWindowShouldClose(glfw_window)) {
		const double time = glfwGetTime();

		glfwPollEvents();
		graphics::internal::FrameData fd = graphics::internal::prepare();
		ImGui_ImplGlfw_NewFrame();

		ImGui::NewFrame();
		application::update(time);
		uniforms::flush(graphics::internal::context.allocator);
		ImGui::Render();

		application::render(fd);
		graphics::internal::submitAndPresent();
	}

err_application:
	application::shutdown();
	pipeline::destroy();
err_pipeline:
	uniforms::destroy(graphics::internal::context.allocator);
err_uniforms:
	octahedron::destroyBuffers(graphics::internal::context.allocator);
err_octahedron_buffers:
	graphics::internal::shutdown();
err_graphics_init:
	ImGui_ImplGlfw_Shutdown();
err_imgui_glfw_init:
	ImGui::DestroyContext();
err_imgui_init:
	glfwDestroyWindow(glfw_window);
err_null_window:
	glfwTerminate();

	return status;
}