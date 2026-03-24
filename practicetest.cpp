#include "practice.h"
#include <iostream>
#include <cstring>

// 打印数组
void print_array(const char *name, const unsigned char *array, int size) {
    std::cout << name << ": ";
    for (int i = 0; i < size; i++) {
        std::cout << (int)array[i] << " ";
    }
    std::cout << std::endl;
}

// 测试函数
void test_multiplex_demultiplex(enum MultiplexType type, const char *type_name) {
    std::cout << "\n=== 测试 " << type_name << " ===" << std::endl;
    
    // 测试数据
    unsigned char a[] = {1, 0, 1, 1, 0, 1};
    unsigned char b[] = {0, 1, 0, 1, 1, 0};
    int a_len = sizeof(a) / sizeof(a[0]);
    int b_len = sizeof(b) / sizeof(b[0]);
    
    // 输出原始数据
    print_array("原始信号A", a, a_len);
    print_array("原始信号B", b, b_len);
    
    // 分配复用信号空间
    unsigned char c[100] = {0};
    int c_size = 100;
    
    // 多路复用
    int result = multiplex(c, c_size, a, a_len, b, b_len, type);
    if (result == 0) {
        print_array("复用信号", c, c_size);
    } else {
        std::cout << "多路复用失败" << std::endl;
        return;
    }
    
    // 分配解复用空间
    unsigned char a_reconstructed[a_len] = {0};
    unsigned char b_reconstructed[b_len] = {0};
    
    // 多路解复用
    result = demultiplex(a_reconstructed, a_len, b_reconstructed, b_len, c, c_size, type);
    if (result == 0) {
        print_array("解复用信号A", a_reconstructed, a_len);
        print_array("解复用信号B", b_reconstructed, b_len);
    } else {
        std::cout << "多路解复用失败" << std::endl;
        return;
    }
    
    // 验证结果
    bool a_match = (memcmp(a, a_reconstructed, a_len) == 0);
    bool b_match = (memcmp(b, b_reconstructed, b_len) == 0);
    
    if (a_match && b_match) {
        std::cout << "测试通过：解复用结果与原始信号一致" << std::endl;
    } else {
        std::cout << "测试失败：解复用结果与原始信号不一致" << std::endl;
    }
}

int main() {
    // 测试统计时分多路复用
    test_multiplex_demultiplex(STATISTICAL_TDM, "统计时分多路复用");
    
    // 测试同步时分多路复用
    test_multiplex_demultiplex(SYNCHRONOUS_TDM, "同步时分多路复用");
    
    // 测试频分多路复用
    test_multiplex_demultiplex(FREQUENCY_DIVISION, "频分多路复用");
    
    // 测试码分多路复用
    test_multiplex_demultiplex(CODE_DIVISION, "码分多路复用");
    
    return 0;
}
