#pragma once

#if defined(_WIN32) || defined(__CYGWIN__)
    #ifdef PLUGIN_EXPORTS
        #define PLUGIN_API __declspec(dllexport)
    #else
        #define PLUGIN_API __declspec(dllimport)
    #endif
#else
    #if __GNUC__ >= 4
        #define PLUGIN_API __attribute__((visibility("default")))
    #else
        #define PLUGIN_API
    #endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

enum PluginType {
    PLUGIN_TYPE_UNARY_FUNC = 0,    // sin(x), ln(x)
    PLUGIN_TYPE_BINARY_OP = 1,     // a ^ b
    PLUGIN_TYPE_BINARY_FUNC = 2    // pow(x, y)
};

enum PluginStatus {
    PLUGIN_SUCCESS = 0,
    PLUGIN_ERROR = 1
};

PLUGIN_API const char* get_plugin_name(void);
PLUGIN_API int get_plugin_type(void);
PLUGIN_API int get_plugin_arity(void);
PLUGIN_API int get_plugin_precedence(void);
PLUGIN_API int get_plugin_associativity(void);
PLUGIN_API const char* get_plugin_description(void);

// Функция вычисления: возвращает PLUGIN_SUCCESS (0) или PLUGIN_ERROR (1)
PLUGIN_API int calculate(const double* args, int num_args, double* out_result, char* err_buf, int err_buf_size);

#ifdef __cplusplus
} // extern "C"

#include <cstddef>

namespace plugin_utils {

inline void set_error(char* err_buf, int err_buf_size, const char* msg) {
    if (!err_buf || err_buf_size <= 0 || !msg) {
        return;
    }
    int i = 0;
    while (i < err_buf_size - 1 && msg[i] != '\0') {
        err_buf[i] = msg[i];
        ++i;
    }
    err_buf[i] = '\0';
}

inline bool check_args(const double* args, int num_args, int expected_args,
                       double* out_result, char* err_buf, int err_buf_size,
                       const char* error_message) {
    if (!args || num_args != expected_args || !out_result) {
        set_error(err_buf, err_buf_size, error_message);
        return false;
    }
    return true;
}

} // namespace plugin_utils
#else
}
#endif
