#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <string>
#include <iostream>

// Підключаємо сам проєкт; його main перейменовується лише тут
#define main app_main
#include "11.1.cpp"
#undef main

class ProcessTXTTest : public ::testing::Test
{
protected:
    const char *fname = "test_tmp.txt";

    void writeFile(const std::string &content)
    {
        std::ofstream out(fname);
        out << content;
    }

    void TearDown() override
    {
        std::remove(fname);
    }
};

// "a,b,c,d": коми на індексах 1, 3, 5 -> позиція 6
TEST_F(ProcessTXTTest, ThreeCommasInOneLine)
{
    writeFile("a,b,c,d\n");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 1);
    EXPECT_EQ(line, 1);
    EXPECT_EQ(pos, 6);
}

// По одній комі в кожному з трьох рядків
TEST_F(ProcessTXTTest, CommasAcrossMultipleLines)
{
    writeFile("a,b\nc,d\ne,f\n");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 1);
    EXPECT_EQ(line, 3);
    EXPECT_EQ(pos, 2);
}

// Дві коми в 1-му рядку, третя на початку 2-го
TEST_F(ProcessTXTTest, ThirdCommaAtLineStart)
{
    writeFile("a,b,\n,x\n");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 1);
    EXPECT_EQ(line, 2);
    EXPECT_EQ(pos, 1);
}

// Ком більше трьох: має повернутися саме третя
TEST_F(ProcessTXTTest, MoreThanThreeCommas)
{
    writeFile(",,,,,\n");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 1);
    EXPECT_EQ(line, 1);
    EXPECT_EQ(pos, 3);
}

// Рівно три коми, без символу нового рядка в кінці
TEST_F(ProcessTXTTest, ExactlyThreeCommasNoTrailingNewline)
{
    writeFile(",,,");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 1);
    EXPECT_EQ(line, 1);
    EXPECT_EQ(pos, 3);
}

// Рівно дві коми: повертає 0, координати не змінюються
TEST_F(ProcessTXTTest, ExactlyTwoCommas)
{
    writeFile("a,b\nc,d\n");
    int line = -1, pos = -1;
    EXPECT_EQ(processTXT(fname, line, pos), 0);
    EXPECT_EQ(line, -1);
    EXPECT_EQ(pos, -1);
}

// Ком немає взагалі
TEST_F(ProcessTXTTest, NoCommas)
{
    writeFile("hello world\nfoo bar\n");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 0);
}

// Порожній файл
TEST_F(ProcessTXTTest, EmptyFile)
{
    writeFile("");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 0);
}

// Файл не існує
TEST_F(ProcessTXTTest, FileDoesNotExist)
{
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT("no_such_file_12345.txt", line, pos), 0);
}

// Порожні рядки враховуються в нумерації
TEST_F(ProcessTXTTest, EmptyLinesCountedInLineNumber)
{
    writeFile("a,\n\n,b\n,c\n");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 1);
    EXPECT_EQ(line, 4);
    EXPECT_EQ(pos, 1);
}

// Третя кома в кінці рядка
TEST_F(ProcessTXTTest, ThirdCommaAtLineEnd)
{
    writeFile("ab,cd,ef,\n");
    int line = 0, pos = 0;
    EXPECT_EQ(processTXT(fname, line, pos), 1);
    EXPECT_EQ(line, 1);
    EXPECT_EQ(pos, 9);
}