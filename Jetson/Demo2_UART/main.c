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
        return EXIT_FAILURE;
    }

    int ret_tx =  pthread_create(&tx_tid, NULL, uart_tx_thread, &ctx);
    if(ret_tx != 0)
    {
        fprintf(stderr, "创建发送线程失败，错误码：%d\n", ret_tx);
        return EXIT_FAILURE;
    }

    int ret_keyboard = pthread_create(&keyboard_tid, NULL, uart_keybread_thread, &ctx);
    if(ret_keyboard != 0)
    {
        fprintf(stderr, "创建键盘线程失败，错误码：%d\n", ret_keyboard);
        return EXIT_FAILURE;
    }
    
}

