#include "practice.h"
#include <cstring>

// 统计时分多路复用
int statistical_tdm_multiplex(unsigned char *c, const int c_size, const unsigned char *a, const int a_len, const unsigned char *b, const int b_len) {
    int i = 0, j = 0, k = 0;
    while (k < c_size && (i < a_len || j < b_len)) {
        if (i < a_len && a[i]) {
            c[k++] = a[i++];
        }
        if (k < c_size && j < b_len && b[j]) {
            c[k++] = b[j++];
        }
        if (i < a_len && !a[i]) {
            i++;
        }
        if (j < b_len && !b[j]) {
            j++;
        }
    }
    return 0;
}

// 统计时分多路解复用
int statistical_tdm_demultiplex(unsigned char *a, const int a_size, unsigned char *b, const int b_size, const unsigned char *c, const int c_len) {
    int i = 0, j = 0, k = 0;
    while (k < c_len && (i < a_size || j < b_size)) {
        if (i < a_size) {
            a[i++] = c[k++];
        }
        if (k < c_len && j < b_size) {
            b[j++] = c[k++];
        }
    }
    // 填充剩余位置为0
    while (i < a_size) {
        a[i++] = 0;
    }
    while (j < b_size) {
        b[j++] = 0;
    }
    return 0;
}

// 同步时分多路复用
int synchronous_tdm_multiplex(unsigned char *c, const int c_size, const unsigned char *a, const int a_len, const unsigned char *b, const int b_len) {
    int i = 0, j = 0, k = 0;
    while (k < c_size && (i < a_len || j < b_len)) {
        if (i < a_len) {
            c[k++] = a[i++];
        }
        if (k < c_size && j < b_len) {
            c[k++] = b[j++];
        }
    }
    return 0;
}

// 同步时分多路解复用
int synchronous_tdm_demultiplex(unsigned char *a, const int a_size, unsigned char *b, const int b_size, const unsigned char *c, const int c_len) {
    int i = 0, j = 0, k = 0;
    while (k < c_len && i < a_size) {
        a[i++] = c[k++];
        if (k < c_len && j < b_size) {
            b[j++] = c[k++];
        }
    }
    // 填充剩余位置为0
    while (i < a_size) {
        a[i++] = 0;
    }
    while (j < b_size) {
        b[j++] = 0;
    }
    return 0;
}

// 频分多路复用
int frequency_division_multiplex(unsigned char *c, const int c_size, const unsigned char *a, const int a_len, const unsigned char *b, const int b_len) {
    int i = 0, k = 0;
    while (k < c_size && i < a_len) {
        c[k] = a[i++];
        k += 2;
    }
    i = 0;
    k = 1;
    while (k < c_size && i < b_len) {
        c[k] = b[i++];
        k += 2;
    }
    return 0;
}

// 频分多路解复用
int frequency_division_demultiplex(unsigned char *a, const int a_size, unsigned char *b, const int b_size, const unsigned char *c, const int c_len) {
    int i = 0, k = 0;
    while (k < c_len && i < a_size) {
        a[i++] = c[k];
        k += 2;
    }
    i = 0;
    k = 1;
    while (k < c_len && i < b_size) {
        b[i++] = c[k];
        k += 2;
    }
    // 填充剩余位置为0
    while (i < a_size) {
        a[i++] = 0;
    }
    i = 0;
    while (i < b_size) {
        b[i++] = 0;
    }
    return 0;
}

// 码分多路复用
int code_division_multiplex(unsigned char *c, const int c_size, const unsigned char *a, const int a_len, const unsigned char *b, const int b_len) {
    // 简单实现：使用不同的码片序列
    // A使用{1, -1}，B使用{1, 1}
    // 由于使用unsigned char，我们用0表示-1
    int i = 0, k = 0;
    while (k + 1 < c_size && i < a_len) {
        if (a[i]) {
            c[k] = 1;  // 1 * 1
            c[k + 1] = 0;  // 1 * -1
        } else {
            c[k] = 0;  // 0 * 1
            c[k + 1] = 1;  // 0 * -1
        }
        k += 2;
        i++;
    }
    i = 0;
    while (k + 1 < c_size && i < b_len) {
        if (b[i]) {
            c[k] = 1;  // 1 * 1
            c[k + 1] = 1;  // 1 * 1
        } else {
            c[k] = 0;  // 0 * 1
            c[k + 1] = 0;  // 0 * 1
        }
        k += 2;
        i++;
    }
    return 0;
}

// 码分多路解复用
int code_division_demultiplex(unsigned char *a, const int a_size, unsigned char *b, const int b_size, const unsigned char *c, const int c_len) {
    // 简单实现：使用不同的码片序列进行相关运算
    // A使用{1, -1}，B使用{1, 1}
    int i = 0, k = 0;
    while (k + 1 < c_len && i < a_size) {
        // 计算与A码片的相关值
        int correlation = c[k] * 1 + (c[k + 1] == 0 ? -1 : c[k + 1]) * (-1);
        a[i++] = (correlation > 0) ? 1 : 0;
        k += 2;
    }
    i = 0;
    k = 0;
    while (k + 1 < c_len && i < b_size) {
        // 计算与B码片的相关值
        int correlation = c[k] * 1 + (c[k + 1] == 0 ? -1 : c[k + 1]) * 1;
        b[i++] = (correlation > 0) ? 1 : 0;
        k += 2;
    }
    // 填充剩余位置为0
    while (i < a_size) {
        a[i++] = 0;
    }
    i = 0;
    while (i < b_size) {
        b[i++] = 0;
    }
    return 0;
}

// 多路复用函数
int multiplex(unsigned char *c, const int c_size, const unsigned char *a, const int a_len, const unsigned char *b, const int b_len, enum MultiplexType type) {
    switch (type) {
        case STATISTICAL_TDM:
            return statistical_tdm_multiplex(c, c_size, a, a_len, b, b_len);
        case SYNCHRONOUS_TDM:
            return synchronous_tdm_multiplex(c, c_size, a, a_len, b, b_len);
        case FREQUENCY_DIVISION:
            return frequency_division_multiplex(c, c_size, a, a_len, b, b_len);
        case CODE_DIVISION:
            return code_division_multiplex(c, c_size, a, a_len, b, b_len);
        default:
            return -1;
    }
}

// 多路解复用函数
int demultiplex(unsigned char *a, const int a_size, unsigned char *b, const int b_size, const unsigned char *c, const int c_len, enum MultiplexType type) {
    switch (type) {
        case STATISTICAL_TDM:
            return statistical_tdm_demultiplex(a, a_size, b, b_size, c, c_len);
        case SYNCHRONOUS_TDM:
            return synchronous_tdm_demultiplex(a, a_size, b, b_size, c, c_len);
        case FREQUENCY_DIVISION:
            return frequency_division_demultiplex(a, a_size, b, b_size, c, c_len);
        case CODE_DIVISION:
            return code_division_demultiplex(a, a_size, b, b_size, c, c_len);
        default:
            return -1;
    }
}
