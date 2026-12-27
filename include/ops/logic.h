#pragma once
#include <stdint.h>
#include "executor/cpu/registers.h"
#include "executor/vm.h"

void ana(VM *, const RegisterType);
void ora(VM *, const RegisterType);
void xra(VM *, const RegisterType);
void ani(VM *, uint8_t);
void ori(VM *, uint8_t);
void xri(VM *, uint8_t);

void cma(VM *);
void stc(VM *);
void cmc(VM *);

void cmp(VM *, const RegisterType);
void cpi(VM *, uint8_t);

void ral(VM *);
void rar(VM *);
void rlc(VM *);
void rrc(VM *);
