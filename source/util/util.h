#ifndef __UTIL_H
#define __UTIL_H

namespace util {

    /// <summary>
    /// Outputs a messaget to std::cerr and aborts the program.
    /// </summary>
    /// <param name="msg">The message.</param>
    inline void abort(const std::string& msg) {
        std::cerr << msg << std::endl;
        std::abort();
    }

}

#endif
