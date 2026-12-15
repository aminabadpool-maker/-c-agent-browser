#ifndef CAB_CALC_H
#define CAB_CALC_H

#define CAB_CALC_BUF_LEN 64

typedef struct {
    char raw[CAB_CALC_BUF_LEN];
    double value;
    int has_value;
} CalcState;

void calc_init(CalcState *calc);
int calc_set_raw(CalcState *calc, const char *text);
int calc_add(CalcState *calc, double delta);
int calc_sub(CalcState *calc, double delta);
int calc_mul(CalcState *calc, double factor);
int calc_div(CalcState *calc, double divisor);
void calc_clear(CalcState *calc);

#endif
