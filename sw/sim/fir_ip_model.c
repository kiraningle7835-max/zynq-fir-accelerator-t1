/* fir_ip_model.c
 * C model of the FIR IP register interface. See fir_ip_model.h.
 * The filter itself is fir_ref(), the same C reference that is checked against the
 * Python golden model.
 */
#include "fir_ip_model.h"
#include "fir_port.h"
#include "fir_ref.h"
#include "fir_driver.h"      /* only for the register offset names, to avoid typing them twice */

static struct {
    uint32_t n;
    int16_t  coef[FIR_NUM_TAPS];
    int16_t  in[FIR_BLOCK_LEN];
    int16_t  out[FIR_BLOCK_LEN];
    int      busy, done, err;
    int      polls_left;        /* STATUS reads still to show 'busy' */
    int      busy_polls;        /* test setting */
    int      hang;              /* test setting */
    uint32_t id;                /* test setting */
    uint32_t cycles;
    uint32_t reads, writes;
} m;

static void soft_reset(void)
{
    m.busy = m.done = m.err = 0;
    m.n = FIR_BLOCK_LEN;
    for (int k = 0; k < FIR_NUM_TAPS; k++) m.coef[k] = 0;
    m.cycles = 0;
}

void model_power_on(void)
{
    soft_reset();
    for (int i = 0; i < FIR_BLOCK_LEN; i++) { m.in[i] = 0; m.out[i] = 0; }
    m.polls_left = 0;
    m.busy_polls = 5;
    m.hang = 0;
    m.id = FIR_ID_VALUE;
    m.reads = m.writes = 0;
}

void     model_set_busy_polls(int n)  { m.busy_polls = n; }
void     model_set_hang(int on)       { m.hang = on; }
void     model_set_id(uint32_t id)    { m.id = id; }
uint32_t model_read_count(void)       { return m.reads; }
uint32_t model_write_count(void)      { return m.writes; }

void fir_port_write32(uintptr_t address, uint32_t value)
{
    m.writes++;
    if (address < MODEL_BASE || address >= MODEL_BASE + 0x1000u) return;
    uint32_t offset = (uint32_t)(address - MODEL_BASE) & ~3u;

    if (offset == FIR_REG_CTRL) {
        if (value & FIR_CTRL_RESET) {                 /* soft reset wins over start */
            soft_reset();
        } else if (value & FIR_CTRL_START) {
            if (m.busy) {
                m.err = 1;                            /* start while busy: ignored and flagged */
            } else {
                m.err = 0;
                m.done = 0;
                m.busy = 1;
                m.polls_left = m.busy_polls;
                m.cycles = m.n + 8u;
                fir_ref(m.in, m.coef, m.out, (int)m.n);   /* the result is ready at once; done comes later */
            }
        }
    } else if (!m.busy) {                             /* settings and input can only change while idle */
        if (offset == FIR_REG_N_SAMPLES) {
            if (value >= 1u && value <= 256u) m.n = value;
        } else if (offset >= FIR_REG_COEF0 && offset < FIR_REG_COEF0 + 4u * FIR_NUM_TAPS) {
            m.coef[(offset - FIR_REG_COEF0) / 4u] = (int16_t)(uint16_t)(value & 0xFFFFu);
        } else if (offset >= FIR_IN_BUF && offset < FIR_IN_BUF + 4u * FIR_BLOCK_LEN) {
            m.in[(offset - FIR_IN_BUF) / 4u] = (int16_t)(uint16_t)(value & 0xFFFFu);
        }
    }
}

uint32_t fir_port_read32(uintptr_t address)
{
    m.reads++;
    if (address < MODEL_BASE || address >= MODEL_BASE + 0x1000u) return 0;
    uint32_t offset = (uint32_t)(address - MODEL_BASE) & ~3u;

    if (offset == FIR_REG_STATUS) {
        if (m.busy && !m.hang) {
            if (m.polls_left > 0) m.polls_left--;
            else { m.busy = 0; m.done = 1; }          /* the block finishes */
        }
        return (uint32_t)(m.busy ? FIR_STATUS_BUSY : 0u)
             | (uint32_t)(m.done ? FIR_STATUS_DONE : 0u)
             | (uint32_t)(m.err  ? FIR_STATUS_ERROR : 0u);
    }
    if (offset == FIR_REG_N_SAMPLES) return m.n;
    if (offset == FIR_REG_ID)        return m.id;
    if (offset == FIR_REG_CYCLES)    return m.cycles;
    if (offset >= FIR_REG_COEF0 && offset < FIR_REG_COEF0 + 4u * FIR_NUM_TAPS)
        return (uint32_t)(int32_t)m.coef[(offset - FIR_REG_COEF0) / 4u];      /* sign-extended */
    if (offset >= FIR_OUT_BUF && offset < FIR_OUT_BUF + 4u * FIR_BLOCK_LEN)
        return (uint32_t)(int32_t)m.out[(offset - FIR_OUT_BUF) / 4u];         /* sign-extended */
    return 0;                                         /* CTRL, IN_BUF, unused offsets */
}
