#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 统计字符数：空格、制表符、换行符均算字符
int count_chars(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("错误：文件打开失败");
        exit(EXIT_FAILURE);
    }

    int count = 0;
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        count++;
    }
    fclose(file);
    return count;
}

// 统计单词数：空格/逗号分隔的片段均视为单词
int count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("错误：文件打开失败");
        exit(EXIT_FAILURE);
    }

    int count = 0;
    int ch;
    int in_word = 0; // 标记是否处于单词中

    while ((ch = fgetc(file)) != EOF) {
        // 分隔符：空格、逗号、制表符、换行符
        if (ch == ' ' || ch == ',' || ch == '\t' || ch == '\n') {
            in_word = 0;
        } else if (!in_word) {
            // 非分隔符且不在单词中 → 新单词开始
            in_word = 1;
            count++;
        }
    }
    fclose(file);
    return count;
}

int main(int argc, char *argv[]) {
    // 检查命令行参数数量是否正确
    if (argc != 3) {
        printf("用法：%s [-c|-w] 文件名\n", argv[0]);
        printf("示例：%s -c input.txt （统计字符数）\n", argv[0]);
        printf("      %s -w input.txt （统计单词数）\n", argv[0]);
        return EXIT_FAILURE;
    }

    // 解析参数并执行统计
    if (strcmp(argv[1], "-c") == 0) {
        int char_count = count_chars(argv[2]);
        printf("字符数：%d\n", char_count);
    } else if (strcmp(argv[1], "-w") == 0) {
        int word_count = count_words(argv[2]);
        printf("单词数：%d\n", word_count);
    } else {
        printf("错误：无效参数 %s\n", argv[1]);
        printf("仅支持 -c（统计字符）和 -w（统计单词）\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}