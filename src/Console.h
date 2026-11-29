#ifndef ROUTEWISE_CONSOLE_H
#define ROUTEWISE_CONSOLE_H
#include "RouteWise.h"
#include <iosfwd>
bool loadData(RouteWise& app, std::istream& input, std::ostream& out);
void runConsole(RouteWise& app, std::istream& input, std::ostream& out);
#endif
