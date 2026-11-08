#define PLUGIN_EXPORTS
#include "PluginInterface.h"
#include <cmath>
#include <string>

extern "C" {

PLUGIN_API const char* get_plugin_name(void) {
    return "sqrt";
}

PLUGIN_API int get_plugin_type(void) {
    return PLUGIN_TYPE_UNARY_FUNC;
}

PLUGIN_API int get_plugin_arity(void) {
    return 1;
}

PLUGIN_API int get_plugin_precedence(void) {
    return 0;
}

PLUGIN_API int get_plugin_associativity(void) {
    return 0;
}

PLUGIN_API const char* get_plugin_description(void) {
    return "Square root function (e.g. sqrt(16) = 4)";
}

PLUGIN_API int calculate(const double* args, int num_args, double* out_result, char* err_buf, int err_buf_size) {
    if (!plugin_utils::check_args(args, num_args, 1, out_result, err_buf, err_buf_size, "sqrt expects exactly 1 argument")) {
        return PLUGIN_ERROR;
    }

    double x = args[0];

    if (x < 0.0) {
        std::string msg = "sqrt: argument cannot be negative (got " + std::to_string(x) + ")";
        plugin_utils::set_error(err_buf, err_buf_size, msg.c_str());
        return PLUGIN_ERROR;
    }

    *out_result = std::sqrt(x);
    return PLUGIN_SUCCESS;
}

} // extern "C"
