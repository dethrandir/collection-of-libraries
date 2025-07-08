#include "../include/BetterOut.hpp"

int main() {
    BetterOut out(true, "logs");
    out.enableColors();

    out.log(BetterOut::OutputType::Info, "Logging info...");
    out.out(false, "Normal output.");
    out.out(true, "Important message!");

    out.setColor(BetterOut::Color::BrightCyan);
    out.out(false, "With default custom color.");

    return 0;
}
