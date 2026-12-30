#pragma once
#include <SDL3/SDL_rect.h>
#include <glm/vec2.hpp>
#include <iostream>
#include <string>

static const int HEADER_SIZE = 25;
static const std::string TEST_HEADER = "Test";

static void Header(const std::string& header) {
    for(int i = 0; i < (HEADER_SIZE - header.size()); i++) 
        std::cout << ' ';

    std::cout << '[' << header << "] ";
}

static void Print(const std::string& header, const SDL_FRect& rect) {
    Header(header);
    std::cout << '(' << rect.x << ", " << rect.y << ") Width: ";
    std::cout << rect.w << ", Height: " << rect.h << '\n';
}

static void Print(const std::string& header, const glm::vec2 vec) {
    Header(header);
    std::cout << '(' << vec.x << ", " << vec.y << ")\n";
}

static void StartTest(const std::string& testName) {
    Header(TEST_HEADER);
    std::cout << "Starting " << testName << "...\n";
}

static void EndTest(const std::string& testName) {
    Header(TEST_HEADER);
    std::cout << "Passed " << testName << "!\n";
}