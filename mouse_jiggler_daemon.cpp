// mouse_jiggler_daemon.cpp
// Smooth background mouse motion daemon for macOS (figure-eight motion)
// Compile: clang++ -std=c++17 -O2 -framework ApplicationServices -o mouse_jiggler_daemon mouse_jiggler_daemon.cpp

#include <ApplicationServices/ApplicationServices.h>
#include <iostream>
#include <thread>
#include <cmath>
#include <chrono>
#include <csignal>
#include <atomic>

static std::atomic<bool> running(true);

void handleSignal(int) {
    running.store(false);
}

CGPoint getMouse() {
    CGEventRef event = CGEventCreate(nullptr);
    CGPoint point = CGEventGetLocation(event);
    CFRelease(event);
    return point;
}

void moveMouseSmooth(double targetX, double targetY, double durationMs = 50.0) {
    CGPoint start = getMouse();
    int steps = 20;
    for (int i = 1; i <= steps; ++i) {
        if (!running.load()) return;
        double t = static_cast<double>(i) / steps;
        double x = start.x + (targetX - start.x) * t;
        double y = start.y + (targetY - start.y) * t;
        CGEventRef move = CGEventCreateMouseEvent(
            nullptr, kCGEventMouseMoved, CGPointMake(x, y), kCGMouseButtonLeft);
        CGEventPost(kCGHIDEventTap, move);
        CFRelease(move);
        std::this_thread::sleep_for(std::chrono::milliseconds((int)(durationMs / steps)));
    }
}

int main() {
    std::signal(SIGINT, handleSignal);
    std::signal(SIGTERM, handleSignal);

    std::cout << "Mouse Jiggler Daemon (figure-eight) starting..." << std::endl;
    std::cout << "Grant Accessibility permission if requested." << std::endl;

    CGPoint origin = getMouse();
    double radius = 10.0;
    double angle = 0.0;
    double speed = 0.04;
    double periodMs = 20;

    while (running.load()) {
        // Figure-eight pattern: parametric Lissajous curve
        double x = origin.x + radius * std::sin(angle);
        double y = origin.y + radius * std::sin(2 * angle) / 2.0;

        moveMouseSmooth(x, y, periodMs);
        angle += speed;
        if (angle > 2 * M_PI) angle -= 2 * M_PI;

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    std::cout << "Mouse Jiggler Daemon stopped." << std::endl;
    return 0;
}
