#ifdef _DEBUG

#include <iostream>

#define ERROR_LOG(msg) std::cout << msg << std::endl

#else

#define ERROR_LOG(msg)

#endif