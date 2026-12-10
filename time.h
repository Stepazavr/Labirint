#pragma once


struct Time {
    inline static float time = 0.0f;

    static void AddTime(float dt) {
        time += dt;
    }

    static void Reset() {
        time = 0.0;
    }
};
