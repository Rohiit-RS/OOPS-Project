#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class UnoException : public std::exception {
protected:
    std::string msg;
public:
    explicit UnoException(const std::string& m = "Uno error") : msg(m) {}
    virtual ~UnoException() noexcept {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class EmptyPileException : public UnoException {
public:
    EmptyPileException() : UnoException("Pile is empty.") {}
};

class DeckExhaustedException : public UnoException {
public:
    DeckExhaustedException() : UnoException("No cards left anywhere in the deck.") {}
};

class InvalidCardException : public UnoException {
public:
    explicit InvalidCardException(const std::string& m) : UnoException("Invalid card: " + m) {}
};

class InputClosedException : public UnoException {
public:
    InputClosedException() : UnoException("Input stream closed.") {}
};

#endif
