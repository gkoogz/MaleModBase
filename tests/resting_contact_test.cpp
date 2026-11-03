#include <malemod/physics/resting_contact.hpp>
#include <cmath>
#include <cstdio>
#include <initializer_list>

int main() {
    using malemod::physics::RestingContactRadius;
    for (float radius : {.1f, 2.52f, 7.f}) {
        for (float padding : {1.2f, 1.25f, 1.3f, 1.35f, 1.4f}) {
            if (RestingContactRadius(radius,padding,0.f)!=radius*padding ||
                RestingContactRadius(radius,padding,1.f)!=radius*padding ||
                std::abs(RestingContactRadius(radius,padding,2.f)-radius)>1e-6f)
                return 1;
            float prior=radius*padding;
            for (int i=1;i<=100;i++) {
                float current=RestingContactRadius(radius,padding,1.f+i*.01f);
                if (!std::isfinite(current) || current<radius-1e-6f || current>prior+1e-6f)
                    return 2;
                prior=current;
            }
        }
    }
    // At rest the skin radius meets the same support plane instead of being
    // held away by the old 40 percent broad envelope.
    const float support=6.f, barrel=2.5f;
    const float oldSeparation=support+barrel*1.4f;
    const float restSeparation=support+RestingContactRadius(barrel,1.4f,2.f);
    if (std::abs((oldSeparation-restSeparation)-1.f)>1e-6f) return 3;
    std::puts("PASS resting contact: preserved firm states, continuous relaxed envelope");
}
