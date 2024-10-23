#include "Render.h"
#include <sstream>
#include <iomanip>
#include <array>
#include <iostream>
#include <random>


GLApp::GLModel GLApp::mdl;
GLApp::TranslationBuf GLApp::tb;

void GLApp::init() {
	glClearColor(1.f, 0.f, 0.f, 1.f);

	GLint w = png::GLHelper::width, h = png::GLHelper::height;
	glViewport(0, 0, w, h);

	//initialize vao and create shader pgm
	mdl.setup_vao();
	mdl.setup_shdrpgm();

    bool fixed_seed = true;
    std::random_device rd;
    std::mt19937 gen((fixed_seed ? 123 : rd())); // Fixed seed for taking screenshot and comparision
    std::uniform_real_distribution<float> dis_translate(-tb.boundaryRange, tb.boundaryRange);
    std::uniform_real_distribution<float> dis_delta(-0.01f, 0.01f);

    // Generate and print random values
    for (int i = 0; i < tb.instance_count; ++i) {
        tb.position_scale.push_back(glm::vec4(dis_translate(gen), dis_translate(gen), tb.quad_scale, tb.quad_scale));
        tb.velocity.push_back(glm::vec2(dis_delta(gen), dis_delta(gen)));
    }



}