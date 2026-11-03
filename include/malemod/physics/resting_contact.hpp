#pragma once

namespace malemod::physics {

// The broad shaft collision padding leaves an air gap in the relaxed state.
// Match the measured barrel there, retaining the final skin-contact pass for
// local surface detail. Preserve the original envelope in states 0 and 1.
// This is contact calibration only: it never moves the pelvic attachment,
// changes the root drive, or lowers the authored surface after simulation.
inline float RestingContactRadius(float bodyRadius, float originalFactor,
                                  float shaftMode) {
    if (shaftMode <= 1.f) return bodyRadius * originalFactor;
    const float t = shaftMode >= 2.f ? 1.f : shaftMode - 1.f;
    const float blend = t*t*t*(t*(t*6.f-15.f)+10.f);
    return bodyRadius * (originalFactor + (1.f-originalFactor)*blend);
}

} // namespace malemod::physics
