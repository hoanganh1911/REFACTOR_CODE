/**
 * @file    app_button_handler.h
 * @brief   Application - Button Handler Module
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Module xử lý sự kiện button ở application level.
 */

#ifndef APP_BUTTON_HANDLER_H
#define APP_BUTTON_HANDLER_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize button handler
 */
void App_Button_Init(void);

/**
 * @brief Process button events (call periodically)
 */
void App_Button_Process(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_BUTTON_HANDLER_H */

