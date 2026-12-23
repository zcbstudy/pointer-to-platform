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



    join_tx:
    
        if(pthread_join(tx_tid,NULL) != 0)
        {
            fprintf(stderr, "回收线程失败\n");
            return EXIT_FAILURE;
        }

    join_rx:
        if(pthread_join(rx_tid,NULL) != 0)
        {
            fprintf(stderr, "回收线程失败\n");
            return EXIT_FAILURE;
        }

    destroy_uart:
        errors = uart_destroy(&ctx);
        if(errors & UART_DESTROY_ERR_TX_COND)
        {
            fprintf(stderr, "TX销毁失败，错误码：%d\n", errors);
        }

        if(errors & UART_DESTROY_ERR_RX_COND)
        {
            fprintf(stderr, "rX销毁失败，错误码：%d\n", errors);
        }

        if(errors & UART_DESTROY_ERR_CLOSE)
        {
            fprintf(stderr, "串口销毁失败，错误码：%d\n", errors);
        }

        if(errors == UART_DESTROY_OK)
        {
            printf("释放完全\n");
        }

    return exit_status;
        

    

}

