#ifndef _ccadical_h_INCLUDED
#define _ccadical_h_INCLUDED

/*------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif
/*------------------------------------------------------------------------*/

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// C wrapper for CaDiCaL's C++ API following IPASIR.

typedef struct CCaDiCaL CCaDiCaL;

struct COption {
  const char *name;
  int def, lo, hi;
};

const char *ccadical_signature (void);
CCaDiCaL *ccadical_init (void);
void ccadical_release (CCaDiCaL *);

void ccadical_add (CCaDiCaL *, int lit);
void ccadical_assume (CCaDiCaL *, int lit);
int ccadical_solve (CCaDiCaL *);
int ccadical_val (CCaDiCaL *, int lit);
int ccadical_failed (CCaDiCaL *, int lit);

void ccadical_set_terminate (CCaDiCaL *, void *state,
                             int (*terminate) (void *state));

void ccadical_set_learn (CCaDiCaL *, void *state, int max_length,
                         void (*learn) (void *state, int *clause));
void ccadical_set_learn2 (CCaDiCaL *, void *state, int max_length,
                          void (*learn) (void *state, int32_t const *clause,
                                         int, void *));

void ccadical_set_fixed_listener (CCaDiCaL *ptr, void *state,
                                  void (*fixed) (void *state, int fixed));
/*------------------------------------------------------------------------*/

// C wrapper for CaDiCaL's C++ API following IPASIR-UP.

struct _CExternalPropagator {
  void *data;
  bool is_lazy;
  bool are_reasons_forgettable;
  void (*notify_assignment)(void *data, const int *lits, size_t size);
  void (*notify_new_decision_level)(void *data);
  void (*notify_backtrack)(void *data, size_t new_level, bool restart);
  bool (*check_found_model)(void *data, const int *model, size_t size);
  int (*decide)(void *data);
  int (*propagate)(void *data);
  int (*add_reason_clause_lit)(void *data, int propagated_lit);
  bool (*has_external_clause)(void *data, bool *is_forgettable);
  int (*add_external_clause_lit)(void *data);
};
typedef struct _CExternalPropagator CExternalPropagator;

extern const CExternalPropagator empty_propagator;

void ccadical_connect_external_propagator(CCaDiCaL *, CExternalPropagator prop);
void ccadical_disconnect_external_propagator(CCaDiCaL *);

void ccadical_add_observed_var(CCaDiCaL *, int var);
void ccadical_add_and_propagate_observed_var(CCaDiCaL *, int lit);
void ccadical_remove_observed_var(CCaDiCaL *, int var);
void ccadical_reset_observed_vars(CCaDiCaL *);
bool ccadical_is_decision(CCaDiCaL *, int lit);
void ccadical_force_backtrack(CCaDiCaL *, size_t new_level);

/*------------------------------------------------------------------------*/

// Non-IPASIR conformant 'C' functions.

void ccadical_constrain (CCaDiCaL *, int lit);
int ccadical_constraint_failed (CCaDiCaL *);
void ccadical_set_option (CCaDiCaL *, const char *name, int val);
struct COption *ccadical_options (CCaDiCaL *wrapper, size_t *len);
void ccadical_limit (CCaDiCaL *, const char *name, int64_t limit);
int ccadical_get_option (CCaDiCaL *, const char *name);
void ccadical_print_statistics (CCaDiCaL *);
int64_t ccadical_active (CCaDiCaL *);
int64_t ccadical_irredundant (CCaDiCaL *);
int ccadical_fixed (CCaDiCaL *, int lit);
int ccadical_trace_proof (CCaDiCaL *, FILE *, const char *);
void ccadical_close_proof (CCaDiCaL *);
void ccadical_conclude (CCaDiCaL *);
void ccadical_terminate (CCaDiCaL *);
void ccadical_freeze (CCaDiCaL *, int lit);
int ccadical_frozen (CCaDiCaL *, int lit);
void ccadical_melt (CCaDiCaL *, int lit);
int ccadical_simplify (CCaDiCaL *);
int ccadical_vars (CCaDiCaL *);
int ccadical_declare_more_variables (CCaDiCaL *, int number_of_vars);
int ccadical_declare_one_more_variable (CCaDiCaL *);
void ccadical_phase (CCaDiCaL *wrapper, int lit);
void ccadical_unphase (CCaDiCaL *wrapper, int lit);

/*------------------------------------------------------------------------*/

// [PATCH] Additional C bindings for C++ Cadical

CCaDiCaL *ccadical_copy(CCaDiCaL *slv);
CCaDiCaL *ccadical_copy_with_propagator(CCaDiCaL *src, CExternalPropagator prop);

struct _CTracer {
	void* data;
	void (*add_original_clause) (void*, int64_t, bool, const int*, size_t, bool);
	void (*add_derived_clause) (void*, int64_t, bool, int, const int*, size_t, const int64_t*, size_t);
	void (*delete_clause) (void*, int64_t, bool, const int*, size_t);
	void (*weaken_minus) (void*, int64_t, const int*, size_t);
	void (*strengthen) (void*, int64_t);
	void (*report_status) (void*, int, int64_t);
	void (*finalize_clause) (void*, int64_t, const int*, size_t);
	void (*begin_proof) (void*, int64_t);
	void (*solve_query) (void*);
	void (*add_assumption) (void*, int);
	void (*add_constraint) (void*, const int*, size_t);
	void (*reset_assumptions) (void*);
	void (*add_assumption_clause) (void*, int64_t, const int*, size_t, const int64_t*, size_t);
	void (*conclude_unsat) (void*, uint8_t, const int64_t*, size_t);
	void (*conclude_sat) (void*, const int*, size_t);
	void (*conclude_unknown) (void*, const int*, size_t);
	void (*demote_clause) (void*, int64_t, const int*, size_t);
};
typedef struct _CTracer CTracer;

void ccadical_connect_proof_tracer (CCaDiCaL *, CTracer tracer, bool antecedents, bool finalize_clauses);
bool ccadical_disconnect_proof_tracer (CCaDiCaL *, void* tracer_data);

/*------------------------------------------------------------------------*/

// Support legacy names used before moving to more IPASIR conforming names.

#define ccadical_reset ccadical_release
#define ccadical_sat ccadical_solve
#define ccadical_deref ccadical_val

/*------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*------------------------------------------------------------------------*/

#endif
