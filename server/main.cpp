#include "PricingServer.hpp"

int main() {
    CdsPricer pricer;
    PricingServer server(pricer);
    server.run(8080);
}
