#pragma once
#include <string>
#include <vector>

class Document {
private:
    std::string title_;
    std::vector<std::string> lines_;
    bool modified_ = false;

public:
    explicit Document(const std::string& title = "Untitled");

    const std::string& getTitle() const;
    void setTitle(const std::string& title);

    const std::vector<std::string>& getLines() const;
    size_t lineCount() const;
    bool isModified() const;
    void setModified(bool modified);

    void appendLine(const std::string& text);
    bool insertLine(size_t index, const std::string& text);
    bool editLine(size_t index, const std::string& text);
    bool deleteLine(size_t index);
    void clear();
};