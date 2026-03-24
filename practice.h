#ifndef PRACTICE_H
#define PRACTICE_H

// 多路复用方式枚举
enum MultiplexType {
    STATISTICAL_TDM,    // 统计时分多路复用
    SYNCHRONOUS_TDM,    // 同步时分多路复用
    FREQUENCY_DIVISION, // 频分多路复用
    CODE_DIVISION       // 码分多路复用
};

// 多路复用函数
// 参数：
//   c: 输出的复用信号序列
//   c_size: 输出序列的大小
//   a: 输入信号序列A
//   a_len: 输入序列A的长度
//   b: 输入信号序列B
//   b_len: 输入序列B的长度
//   type: 多路复用方式
// 返回值：
//   成功返回0，失败返回-1
int multiplex(unsigned char *c, const int c_size, const unsigned char *a, const int a_len, const unsigned char *b, const int b_len, enum MultiplexType type);

// 多路解复用函数
// 参数：
//   a: 输出的原始信号序列A
//   a_size: 输出序列A的大小
//   b: 输出的原始信号序列B
//   b_size: 输出序列B的大小
//   c: 输入的复用信号序列
//   c_len: 输入序列的长度
//   type: 多路复用方式
// 返回值：
//   成功返回0，失败返回-1
int demultiplex(unsigned char *a, const int a_size, unsigned char *b, const int b_size, const unsigned char *c, const int c_len, enum MultiplexType type);

#endif // PRACTICE_H
