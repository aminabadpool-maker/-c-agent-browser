#include "calc.h"

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void calc_init(CalcState *calc) {
    if (!calc) return;
    memset(calc, 0, sizeof(*calc));
}

int calc_set_raw(CalcState *calc, const char *text) {
    if (!calc || !text) return -1;
    size_t len = strlen(text);
    if (len >= CAB_CALC_BUF_LEN) return -1;
    memcpy(calc->raw, text, len + 1);

    errno = 0;
    char *endptr = NULL;
    double parsed = strtod(text, &endptr);
    if (errno == 0 && endptr != text && isfinite(parsed)) {
        calc->value = parsed;
        calc->has_value = 1;
    } else {
        calc->value = 0.0;
        calc->has_value = 0;
    }
    return 0;
}

static void calc_sync_raw(CalcState *calc) {
    snprintf(calc->raw, CAB_CALC_BUF_LEN, "%.6g", calc->value);
}

int calc_add(CalcState *calc, double delta) {
    if (!calc || !calc->has_value || !isfinite(delta)) return -1;
    double next = calc->value + delta;
    if (!isfinite(next)) return -1;
    calc->value = next;
    calc_sync_raw(calc);
    return 0;
}

int calc_sub(CalcState *calc, double delta) {
    if (!calc || !calc->has_value || !isfinite(delta)) return -1;
    double next = calc->value - delta;
    if (!isfinite(next)) return -1;
    calc->value = next;
    calc_sync_raw(calc);
    return 0;
}

int calc_mul(CalcState *calc, double factor) {
    if (!calc || !calc->has_value || !isfinite(factor)) return -1;
    double next = calc->value * factor;
    if (!isfinite(next)) return -1;
    calc->value = next;
    calc_sync_raw(calc);
    return 0;
}

int calc_div(CalcState *calc, double divisor) {
    if (!calc || !calc->has_value || !isfinite(divisor) || divisor == 0.0) return -1;
    double next = calc->value / divisor;
    if (!isfinite(next)) return -1;
    calc->value = next;
    calc_sync_raw(calc);
    return 0;
}

void calc_clear(CalcState *calc) {
    if (!calc) return;
    calc_init(calc);
}
