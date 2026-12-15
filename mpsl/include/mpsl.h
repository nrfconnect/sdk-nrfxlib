/*
 * Copyright (c) Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/**
 * @file mpsl.h
 *
 * @defgroup mpsl Multiprotocol Service Layer interface
 *
 * The main APIs needed to configure, enable, and use the MPSL.
 * @{
 */

#ifndef MPSL_H__
#define MPSL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "nrfx.h"
#include "nrf_errno.h"
#include "mpsl_clock.h"
#include "mpsl_hwres.h"
#include "mpsl_hwres_ppi.h"

/** @brief High IRQ priority
 *
 *  High IRQ priority is used for realtime scheduling. It
 *  should not be used except when inside radio
 *  timeslot by the owner of the timeslot */
#define MPSL_HIGH_IRQ_PRIORITY 0

/** @brief Size of build revision array in bytes. */
#define MPSL_BUILD_REVISION_SIZE 20

/** @brief    Function prototype for the assert handler.
 *
 * The assertion handler will be called whenever MPSL detects
 * an internal error it cannot recover from.
 * The assertion handler may be called from any execution context,
 * including interrupt context.
 *
 * The application may log the assertion information and provide the
 * information to Nordic Semiconductor for analysis.
 *
 * MPSL will disable all interrupts prior to calling the
 * assertion handler. MPSL will reset the chip if the
 * application returns from this function.
 *
 * @param[in] file   The filename where the assertion occurred.
 * @param[in] line   The line number where the assertion occurred.
 */
typedef void (*mpsl_assert_handler_t)(const char * const file, const uint32_t line);

/** @brief     MPSL initialization
 *
 * @param[in]  p_clock_config    Clock configuration.
                                 If NULL the LF clock will be configured as an RC source with rc_ctiv =
                                 @ref MPSL_RECOMMENDED_RC_CTIV, .rc_temp_ctiv =
                                 @ref MPSL_RECOMMENDED_RC_TEMP_CTIV, and .accuracy_ppm = @ref MPSL_DEFAULT_CLOCK_ACCURACY_PPM.
                                 The parameter is not used when external clock driver is registered @ref mpsl_clock_ctrl_source_register().
 * @param[in]  low_prio_irq      IRQ to pend when low priority processing should be executed. The application
 *                               shall call @ref mpsl_low_priority_process after this IRQ has occurred.
 * @param[in]  p_assert_handler  Pointer to MPSL assert handler.
 *
 * @note If `CONFIG_SYSTEM_CLOCK_NO_WAIT` is set to 0,
 *       never modify the SEVONPEND flag in the SCR register,
 *       while this function is executing.
 *       Doing so might lead to a deadlock.
 *
 * @note For nRF54H SoC series the function always waits for LFCLK to be ready. The LFCLK is handled by system controller
 *       so response must arrive from other domain. That shall be done in non-blocking context. To do not change
 *       requirements for other MPSL APIs delayed wait for LFCLK is not allowed for the nRF54H SoC series.
 *
 * @note For nRF54H SoC series it is required to call @ref mpsl_clock_ctrl_source_register() before this function.
 *
 * @note If only Front End Module functionality is needed, @ref mpsl_fem_init can be called instead.
 *
 * @retval  0               MPSL is successfully initialized.
 * @retval  -NRF_EPERM      MPSL is already initialized.
 * @retval  -NRF_EINVAL     Invalid parameters supplied,
 *                          or no clock ctrl source is registered for nRF54H series.
 */
int32_t mpsl_init(mpsl_clock_lfclk_cfg_t const * p_clock_config, IRQn_Type low_prio_irq, mpsl_assert_handler_t p_assert_handler);

/** @brief      Uninitialize MPSL. Stops clocks and scheduler. This will release all peripherals and
 *             reduce power usage.
 *
 * @note       This function assumes no protocol stacks are running, and no timeslots are requested.
 *             All initialized protocol stacks need to be stopped before calling this function.
 *             Failing to do so will lead to undefined behavior.
 *
 * @note       The clock control stays available after this function is called.
 *             @ref mpsl_clock_hfclk_src_request, @ref mpsl_clock_hfclk_src_release and
 *             @ref mpsl_calibration_timer_handle can still be called, and @ref MPSL_IRQ_CLOCK_Handler
 *             must still handle the POWER_CLOCK interrupt. While the RC oscillator is calibrated,
 *             MPSL also keeps using the TEMP peripheral.
 */
void mpsl_uninit(void);

/** @brief      Returns true if MPSL is already initialized, false otherwise.
 *
 *  @returns    True if initialized, false if not.
 */
bool mpsl_is_initialized(void);

/** @brief MPSL tokenized log handlers.
 *
 *  Registered with @ref mpsl_log_handlers_set().
 *  Structure includes multiple callbacks for formatted log messages
 *  with up to 3 formatted arguments.
 *
 *  @param[in] id      Unique log entry id. Consists of library id (3rd byte) and unique message id (two least significant bytes).
 *  @param[in] a0..a2  Captured argument words.
 */
typedef struct mpsl_log_handlers {
	void (*log0)(uint32_t id);
	void (*log1)(uint32_t id, uint32_t a0);
	void (*log2)(uint32_t id, uint32_t a0, uint32_t a1);
	void (*log3)(uint32_t id, uint32_t a0, uint32_t a1, uint32_t a2);
} mpsl_log_handlers_t;

/** @brief Register the handlers for the log library
 *
 * When the log handlers are registered, MPSL and dependent libraries will call
 * functions provided in @p handlers.
 *
 * @param[in] handlers  The log handlers, or NULL to disable log forwarding.
 *                      The handlers are copied and stored internally.
 *
 * @retval 0           Success.
 * @retval -NRF_EPERM  This API must be called before @ref mpsl_init().
 */
int32_t mpsl_log_handlers_set(const mpsl_log_handlers_t *handlers);

/** @brief Obtain build revision
 *
 * The application must provide a buffer that is at least @ref MPSL_BUILD_REVISION_SIZE
 * bytes long. MPSL will copy the build revision to the provided buffer.
 *
 *  @param[in,out] p_build_revision  Build revision.
 *
 * @retval 0              Success
 * @retval -NRF_EINVAL    Invalid argument provided
 */
int32_t mpsl_build_revision_get(uint8_t * p_build_revision);

/** @brief      RADIO interrupt handler
 *
 * @note       This handler should be placed in the interrupt vector table.
 *             The interrupt priority level should be priority 0.
 */
void MPSL_IRQ_RADIO_Handler(void);

/** @brief      RTC0 interrupt handler
 *
 * For nRF52 and nRF53 series the RTC timer is NRF_RTC0.
 * For nRF54 series devices, the RTC timer corresponds to NRF_GRTC.
 *
 * @note       This handler should be placed in the interrupt vector table.
 *             The interrupt priority level should be priority 0
 */
void MPSL_IRQ_RTC0_Handler(void);

/** @brief      TIMER0 interrupt handler.
 *
 * The timer being used is defined by @ref MPSL_TIMER0.
 *
 * @note       This handler should be placed in the interrupt vector table.
 *             The interrupt priority level should be priority 0
 */
void MPSL_IRQ_TIMER0_Handler(void);

/** @brief      POWER_CLOCK interrupt handler
 *
 * @note       This handler should be placed in the interrupt vector table.
 *             The interrupt priority level should be lower than priority 0.
 *
 * @note       This API is not available on the nRF54H series.
 */
void MPSL_IRQ_CLOCK_Handler(void);

/** @brief MPSL low priority processing handler.
 *
 * @note This handler should be called when MPSL signals low priority processing should be executed
 *       (via low_prio_irq provided to @ref mpsl_init) within reasonable time (a at least a few
 *       100 ms). The caller is responsible to ensure this function is not called concurrently with
 *       any other low priority MPSL API functions, for more information see thread safety in the
 *       MPSL documentation.
 */
void mpsl_low_priority_process(void);

/** @brief Application needs to call this when calibration shall occur.
 *
 * In the nRF Connect SDK, it is designed to be called with a
 * period of CONFIG_CLOCK_CONTROL_NRF_CALIBRATION_PERIOD.
 *
 * @note This API is not available on the nRF54H series.
 *       See also @ref mpsl_clock_ctrl_source_register().
 *
 * @note This function can also be called while MPSL is uninitialized.
 */
void mpsl_calibration_timer_handle(void);

/**
 * @defgroup mpsl_low_latency_callbacks MPSL low-latency callbacks
 *
 * Application-implemented callbacks invoked by MPSL on nRF54L and nRF71 Series devices.
 * Use @ref mpsl_low_latency_acquire_callback before time-critical MPSL work
 * (for example around radio activity) and @ref mpsl_low_latency_release_callback
 * when that work is finished so the platform can relax NVM latency and related
 * settings.
 *
 * When time-critical events are back-to-back, MPSL may skip release between
 * events and only call release after the last event; implementations must
 * tolerate skipped intermediate releases (for example by counting acquires).
 *
 * @{
 */

/** @brief Acquire low-latency settings to the system.
 *
 * Prepare the system for time-critical execution (for example by placing
 * the NVM controller in low-latency mode). Called by MPSL; do not call
 * from application code.
 */
 void mpsl_low_latency_acquire_callback(void);

 /** @brief Release low-latency settings from the system.
  *
  * Release the low-latency settings from the system when low-latency operation
  * is no longer required. Called by MPSL; do not call from application code.
  */
 void mpsl_low_latency_release_callback(void);
 /** @} */

/** @brief Optimized memory copy helper.
 *
 * Copy memory using MPSL's internal memcpy implementation.
 * This function is optimized for the MPSL target platform.
 *
 * @param[out] p_dest     Destination buffer.
 * @param[in]  p_src      Source buffer.
 * @param[in]  num_bytes  Number of bytes to copy.
 *
 * @return Pointer to @p p_dest.
 */
void * mpsl_memcpy(void * restrict p_dest, const void * restrict p_src, size_t num_bytes);

#ifdef __cplusplus
}
#endif

#endif // MPSL_H__

/**@} */
