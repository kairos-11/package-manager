//
// Created by kairos on 10/12/25.
//
#include <gtest/gtest.h>
#include "../io/io.h"
#include <sstream>
#include <stdexcept>
#include <limits>

// ===================================================================================
// ТЕСТЫ ДЛЯ readLine
// ===================================================================================

TEST(IOTest, ReadLine_ValidInput) {
    std::istringstream input("Hello World\n");
    std::string result = readLine(input);
    EXPECT_EQ(result, "Hello World");
}

TEST(IOTest, ReadLine_EmptyLine) {
    std::istringstream input("\n");
    std::string result = readLine(input);
    EXPECT_EQ(result, "");
}

TEST(IOTest, ReadLine_MultipleLines) {
    std::istringstream input("First\nSecond\n");
    EXPECT_EQ(readLine(input), "First");
    EXPECT_EQ(readLine(input), "Second");
}

// ===================================================================================
// ТЕСТЫ ДЛЯ readVal (через readInt и readDouble)
// ===================================================================================

TEST(IOTest, ReadInt_ValidInput) {
    std::istringstream input("42\n");
    int result = readInt(input);
    EXPECT_EQ(result, 42);
}

TEST(IOTest, ReadInt_WithExtraWhitespace) {
    std::istringstream input("  123  \n");
    int result = readInt(input);
    EXPECT_EQ(result, 123);
}

TEST(IOTest, ReadInt_InvalidInput_Recovery) {
    std::istringstream input("abc\n123\n");
    // Перехватываем cerr, чтобы не засорять вывод
    std::streambuf* orig_cerr = std::cerr.rdbuf();
    std::ostringstream cerr_capture;
    std::cerr.rdbuf(cerr_capture.rdbuf());

    int result = readInt(input);

    std::cerr.rdbuf(orig_cerr); // восстанавливаем

    EXPECT_EQ(result, 123);
    EXPECT_NE(cerr_capture.str().find("Invalid input"), std::string::npos);
}

TEST(IOTest, ReadDouble_ValidInput) {
    std::istringstream input("3.14159\n");
    double result = readDouble(input);
    EXPECT_DOUBLE_EQ(result, 3.14159);
}

TEST(IOTest, ReadDouble_InvalidInput_Recovery) {
    std::istringstream input("xyz\n2.718\n");

    std::streambuf* orig_cerr = std::cerr.rdbuf();
    std::ostringstream cerr_capture;
    std::cerr.rdbuf(cerr_capture.rdbuf());

    double result = readDouble(input);

    std::cerr.rdbuf(orig_cerr);

    EXPECT_DOUBLE_EQ(result, 2.718);
    EXPECT_NE(cerr_capture.str().find("Invalid input"), std::string::npos);
}

// ===================================================================================
// ТЕСТЫ ОБРАБОТКИ ОШИБОК
// ===================================================================================

TEST(IOTest, ProcessError_BadStream) {
    std::istringstream input("test");
    input.setstate(std::ios::badbit);
    EXPECT_THROW(process_error(input), std::runtime_error);
}

TEST(IOTest, ProcessError_EofStream) {
    std::istringstream input("");
    // Достигаем EOF
    std::string dummy;
    std::getline(input, dummy);
    EXPECT_TRUE(input.eof());
    EXPECT_THROW(process_error(input), std::runtime_error);
}

TEST(IOTest, ProcessError_FailStream) {
    std::istringstream input("not_a_number");
    int x;
    input >> x; // установит failbit
    EXPECT_TRUE(input.fail());

    // process_error не кидает исключение при failbit, а очищает поток
    std::streambuf* orig_cerr = std::cerr.rdbuf();
    std::ostringstream cerr_capture;
    std::cerr.rdbuf(cerr_capture.rdbuf());

    process_error(input);

    std::cerr.rdbuf(orig_cerr);

    EXPECT_FALSE(input.fail()); // флаг сброшен
    EXPECT_NE(cerr_capture.str().find("Invalid input"), std::string::npos);
}

// ===================================================================================
// ИНТЕГРАЦИОННЫЕ ТЕСТЫ
// ===================================================================================

TEST(IOTest, ReadInt_MultipleInvalidInputs) {
    std::istringstream input("a\nb\nc\n42\n");

    std::streambuf* orig_cerr = std::cerr.rdbuf();
    std::ostringstream cerr_capture;
    std::cerr.rdbuf(cerr_capture.rdbuf());

    int result = readInt(input);

    std::cerr.rdbuf(orig_cerr);

    EXPECT_EQ(result, 42);
    // Должно быть 3 сообщения об ошибке
    size_t count = 0;
    std::string msg = cerr_capture.str();
    size_t pos = msg.find("Invalid input");
    while (pos != std::string::npos) {
        count++;
        pos = msg.find("Invalid input", pos + 1);
    }
    EXPECT_EQ(count, 3);
}

TEST(IOTest, ReadDouble_NegativeNumber) {
    std::istringstream input("-15.5\n");
    double result = readDouble(input);
    EXPECT_DOUBLE_EQ(result, -15.5);
}

TEST(IOTest, ReadInt_Zero) {
    std::istringstream input("0\n");
    int result = readInt(input);
    EXPECT_EQ(result, 0);
}

TEST(IOTest, ReadLine_AfterFailedRead) {
    std::istringstream input("abc\nHello\n");

    // Сначала попробуем прочитать число (упадёт)
    std::streambuf* orig_cerr = std::cerr.rdbuf();
    std::ostringstream cerr_capture;
    std::cerr.rdbuf(cerr_capture.rdbuf());

    int x;
    input >> x; // failbit установлен
    if (input.fail()) {
        process_error(input);
    }

    std::cerr.rdbuf(orig_cerr);

    // Теперь прочитаем строку
    std::string result = readLine(input);
    EXPECT_EQ(result, "Hello");
}