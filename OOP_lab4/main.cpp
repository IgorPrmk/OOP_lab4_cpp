#include "Park.h"

int main() {
    try {
        configure_logging();

        Park myPark;
        UI::run(myPark);
    }
    catch (const MyBaseException& exception) {
        log_exception(exception);
        std::cout << "A critical error." << std::endl;
    }
    catch (...) {
        std::cerr << "Unknown exception." << std::endl;
    }

    return 0;
}