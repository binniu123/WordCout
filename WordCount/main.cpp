#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 判断是否是分隔符
int isDelimiter(char c)
{
    return c == ' ' || c == '\n' || c == '\t' || c == ',';
}

int main(int argc, char* argv[])
{
    // =====================
    // 1. 参数检查
    // =====================
    if (argc != 3)
    {
        printf("Usage: wordCount.exe [-c|-w] input.txt\n");
        return 1;
    }

    char* param = argv[1];
    char* filename = argv[2];

    // =====================
    // 2. 打开文件
    // =====================
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        printf("Error: Cannot open file \"%s\"\n", filename);
        return 1;
    }

    // =====================
    // 3. 功能选择
    // =====================
    if (strcmp(param, "-c") == 0)
    {
        // ===== 字符统计 =====
        long long count = 0;
        int ch;

        while ((ch = fgetc(fp)) != EOF)
        {
            count++;
        }

        printf("字符数：%lld\n", count);
    }
    else if (strcmp(param, "-w") == 0)
    {
        // ===== 单词统计 =====
        long long wordCount = 0;
        int inWord = 0;
        int ch;

        while ((ch = fgetc(fp)) != EOF)
        {
            if (isDelimiter((char)ch))
            {
                if (inWord)
                {
                    wordCount++;
                    inWord = 0;
                }
            }
            else
            {
                inWord = 1;
            }
        }

        // 文件结尾是单词
        if (inWord)
        {
            wordCount++;
        }

        printf("单词数：%lld\n", wordCount);
    }
    else
    {
        printf("Error: Invalid parameter \"%s\"\n", param);
        printf("Use -c for character count or -w for word count.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}