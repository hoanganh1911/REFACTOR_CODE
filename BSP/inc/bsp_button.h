/**
 * @file    bsp_button.h
 * @brief   Board Support Package - Button Driver
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * BSP Button driver cung cấp interface để đọc trạng thái button trên board.
 */

#ifndef BSP_BUTTON_H
#define BSP_BUTTON_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include <stdbool.h>

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief Button identifiers
 */
typedef enum {
    BSP_BUTTON_1 = 0,   /**< Button 1 (e.g., User button) */
    BSP_BUTTON_2,       /**< Button 2 */
    BSP_BUTTON_MAX
} BSP_BUTTON_t;

/**
 * @brief Button state
 */
typedef enum {
    BSP_BUTTON_RELEASED = 0,
    BSP_BUTTON_PRESSED
} BSP_BUTTON_State_t;

/**
 * @brief BSP status codes
 */
typedef enum {
    BSP_BUTTON_OK = 0,
    BSP_BUTTON_ERROR,
    BSP_BUTTON_INVALID_PARAM
} BSP_BUTTON_Status_t;

/**
 * @brief Button callback function type
 */
typedef void (*BSP_BUTTON_Callback_t)(BSP_BUTTON_t button);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize all buttons
 * @return BSP_BUTTON_OK if successful
 */
BSP_BUTTON_Status_t BSP_BUTTON_Init(void);

/**
 * @brief Read button state
 * @param button Button identifier
 * @return Button state (PRESSED or RELEASED)
 */
BSP_BUTTON_State_t BSP_BUTTON_GetState(BSP_BUTTON_t button);

/**
 * @brief Check if button is pressed
 * @param button Button identifier
 * @return true if button is pressed
 */
bool BSP_BUTTON_IsPressed(BSP_BUTTON_t button);

/**
 * @brief Register callback for button press event
 * @param button Button identifier
 * @param callback Callback function
 * @return BSP_BUTTON_OK if successful
 */
BSP_BUTTON_Status_t BSP_BUTTON_RegisterCallback(BSP_BUTTON_t button,
                                                 BSP_BUTTON_Callback_t callback);

/**
 * @brief Process button events (debouncing, callbacks)
 * @note Should be called periodically (e.g., in main loop or timer ISR)
 */
void BSP_BUTTON_Process(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_BUTTON_H */

