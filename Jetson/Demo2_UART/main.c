#include "uart.h"

#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    UartContext ctx;
    pthread_t rx_tid;
    pthread_t tx_tid;
    pthread_t keyboard_tid;
    int exit_status = EXIT_FAILURE;
    UartDestroyResult errors;
    UartJoinResult join_errors = UART_JOIN_OK;

    if(argc != 2)
    {
        fprintf(stderr, "请输入串口设备路\n");
        return EXIT_FAILURE;
    }

    UartResult result = uart_init(&ctx , argv[1]);
    if(result != UART_OK)
    {
        fprintf(stderr, "串口初始化失败，错误码：%d\n", result);
        return EXIT_FAILURE;
    }

    int ret_rx = pthread_create(&rx_tid, NULL, uart_rx_thread, &ctx);
    if(ret_rx != 0)
    {
        fprintf(stderr, "创建接收线程失败，错误码：%d\n", ret_rx);
        goto destroy_uart;
    }

    int ret_tx =  pthread_create(&tx_tid, NULL, uart_tx_thread, &ctx);
    if(ret_tx != 0)
    {
        fprintf(stderr, "创建发送线程失败，错误码：%d\n", ret_tx);
        uart_request_stop(&ctx);
        goto join_rx;
    }

    int ret_keyboard = pthread_create(&keyboard_tid, NULL, uart_keybread_thread, &ctx);
    if(ret_keyboard != 0)
    {
        fprintf(stderr, "创建键盘线程失败，错误码：%d\n", ret_keyboard);
        uart_request_stop(&ctx);
        goto join_tx;
    }

    uart_rx_process(&ctx);
    exit_status = EXIT_SUCCESS;

    if(pthread_join(keyboard_tid , NULL) != 0)
    {
        fprintf(stderr, "回收线程失败\n");
        join_errors |= UART_JOIN_ERR_KEYBOARD;
    }


    join_tx:
    
        if(pthread_join(tx_tid,NULL) != 0)
        {
            fprintf(stderr, "回收线程失败\n");
            join_errors |= UART_JOIN_ERR_TX;
        }

    join_rx:
        if(pthread_join(rx_tid,NULL) != 0)
        {
            fprintf(stderr, "回收线程失败\n");
            
            join_errors |= UART_JOIN_ERR_RX;
        }

    destroy_uart:
        if(join_errors != UART_JOIN_OK)
        {
            fprintf(stderr, "线程回收异常，跳过资源销毁，错误掩码 0x%X\n", join_errors);
            return EXIT_FAILURE;
        }
        errors = uart_destroy(&ctx);
       
        if(errors != UART_DESTROY_OK)
        {
        fprintf(stderr, "UART资源销毁失败，错误掩码 0x%X\n",errors);
        exit_status = EXIT_FAILURE;
        }else
        {
            printf("释放完全\n");
        }

    return exit_status;
}

