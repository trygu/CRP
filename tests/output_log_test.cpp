#include "WrapCRP.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>

int main(int argc, char **argv) {
    if (argc != 3) return 1;
    const std::string log = argv[1];
    std::remove(log.c_str());
    double upper = 1.0e40, lower = 0.0, jump = 0.0, used = 0.0;
    long count = 0, error = 0;
    char solver[] = "SCIP";
    char solution[] = "";
    char statistics[] = "";
    int result = do_round(solver, argv[2], 10, &upper, &lower, 0,
                          solution, statistics, nullptr,
                          const_cast<char *>(log.c_str()), 0, 0, nullptr,
                          &jump, &count, &used, &error);
    // The solver may fail, but its log must not replace process stdout.
    std::fputs("stdout is still the caller's\n", stdout);
    std::fflush(stdout);
    std::ifstream input(log);
    const std::string text((std::istreambuf_iterator<char>(input)),
                           std::istreambuf_iterator<char>());
    std::remove(log.c_str());
    return result == 1 && text.find("ERROR: it is not possible to open file")
                                  != std::string::npos
           && text.find("stdout is still the caller's") == std::string::npos
           ? 0 : 1;
}
