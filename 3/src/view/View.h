#ifndef VIEW_H
#define VIEW_H

#include <string>
#include <vector>
#include <memory>

class View {
public:
    View();
    virtual ~View() = default;

    // Display methods
    virtual void displayMainMenu();
    virtual void displayPackageList(const std::vector<std::string>& packageNames);
    virtual void displayPackageInfo(const std::string& packageInfo);
    virtual void displayMessage(const std::string& message);
    virtual void displayError(const std::string& error);
    virtual void displayUpdateResults(const std::vector<std::string>& results);

    // Input methods
    virtual std::string getPackageNameInput();
    virtual std::string getChoiceInput();
    virtual std::vector<std::string> getPackageListInput();
    virtual int getPartsCountInput();

    // Action selection
    virtual int getActionChoice();

    // Render the entire interface
    virtual void render();
    
    // Clear the screen/output
    virtual void clear();
};

#endif // VIEW_H