#ifndef CRP_OUTPUT_H
#define CRP_OUTPUT_H

#ifdef __cplusplus
extern "C" {
#endif

/* CRP's per-call log sink. Never redirect the host process's stdout. */
int CRPprintf(const char *format, ...);

#ifdef __cplusplus
}
#endif

#define printf CRPprintf

#endif
