#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include <algorithm>

// For hiding password input
#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;

// Function to read password without showing it on screen
string getHiddenPassword() {
    string password;

#ifdef _WIN32
    // Windows
    char ch;
    while ((ch = _getch()) != '\r') {          // Enter key
        if (ch == '\b') {                      // Backspace
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        } else {
            password += ch;
            cout << '*';
        }
    }
#else
    // Linux / macOS
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    getline(cin, password);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif

    cout << endl;
    return password;
}

// ========================
//       USER CLASS
// ========================
class User {
private:
    string username;
    string password;
    string phoneNumber;
    string status;
    string lastSeen;

public:
    User() {
        username = "";
        password = "";
        phoneNumber = "";
        status = "Offline";
        updateLastSeen();
    }

    User(string uname, string pwd, string phone) {
        username = uname;
        password = pwd;
        phoneNumber = phone;
        status = "Online";
        updateLastSeen();
    }

    string getUsername() const { return username; }
    string getPhoneNumber() const { return phoneNumber; }
    string getStatus() const { return status; }
    string getLastSeen() const { return lastSeen; }

    void setStatus(string newStatus) { status = newStatus; }
    void setPhoneNumber(string phone) { phoneNumber = phone; }

    void updateLastSeen() {
        time_t now = time(0);
        char* dt = ctime(&now);
        lastSeen = string(dt);
        if (!lastSeen.empty() && lastSeen.back() == '\n') {
            lastSeen.pop_back();
        }
    }

    bool checkPassword(string pwd) const {
        return password == pwd;
    }

    void changePassword(string newPwd) {
        password = newPwd;
    }
};

// ========================
//      MESSAGE CLASS
// ========================
class Message {
private:
    string sender;
    string content;
    string timestamp;
    string status;
    Message* replyTo;

public:
    Message() {
        sender = "";
        content = "";
        timestamp = "";
        status = "";
        replyTo = nullptr;
    }

    Message(string sndr, string cntnt) {
        sender = sndr;
        content = cntnt;
        time_t now = time(0);
        timestamp = ctime(&now);
        if (!timestamp.empty() && timestamp.back() == '\n') {
            timestamp.pop_back();
        }
        status = "sent";
        replyTo = nullptr;
    }

    string getContent() const { return content; }
    string getSender() const { return sender; }
    string getTimestamp() const { return timestamp; }
    string getStatus() const { return status; }
    Message* getReplyTo() const { return replyTo; }

    void setStatus(string newStatus) { status = newStatus; }
    void setReplyTo(Message* msg) { replyTo = msg; }

    void updateTimestamp() {
        time_t now = time(0);
        timestamp = ctime(&now);
        if (!timestamp.empty() && timestamp.back() == '\n') {
            timestamp.pop_back();
        }
    }

    void display() const {
        if (replyTo != nullptr) {
            cout << "Replying to: " << replyTo->getSender() << ": " << replyTo->getContent() << endl;
        }
        cout << "[" << timestamp << "] " << sender << ": " << content << " (" << status << ")" << endl;
    }

    void addEmoji(string emojiCode) {
        if (emojiCode.empty()) return;

        string replacement = "";
        if (emojiCode == ":)") replacement = "😊";
        else if (emojiCode == ":(") replacement = "☹️";
        else if (emojiCode == ":D") replacement = "😄";
        else if (emojiCode == "<3") replacement = "❤️";
        else if (emojiCode == ":thumbsup:") replacement = "👍";
        else return;

        size_t index = content.find(emojiCode);
        while (index != string::npos) {
            content.replace(index, emojiCode.length(), replacement);
            index = content.find(emojiCode, index + replacement.length());
        }
    }
};

// ========================
//       CHAT CLASS (BASE)
// ========================
class Chat {
protected:
    vector<string> participants;
    vector<Message> messages;
    string chatName;

public:
    Chat() {
        chatName = "";
    }

    Chat(vector<string> users, string name) {
        participants = users;
        chatName = name;
    }

    virtual ~Chat() {}

    void addMessage(const Message& msg) {
        messages.push_back(msg);
    }

    bool deleteMessage(int index, const string& username) {
        if (index < 0 || index >= (int)messages.size()) {
            return false;
        }
        if (messages[index].getSender() != username) {
            return false;
        }

        // Clear dangling replyTo pointers
        for (size_t i = 0; i < messages.size(); ++i) {
            if ((int)i != index && messages[i].getReplyTo() == &messages[index]) {
                messages[i].setReplyTo(nullptr);
            }
        }

        messages.erase(messages.begin() + index);
        return true;
    }

    virtual void displayChat() const {
        if (messages.empty()) {
            cout << "(No messages yet)" << endl;
        } else {
            cout << "Messages:" << endl;
            for (size_t i = 0; i < messages.size(); ++i) {
                cout << i << ". ";
                messages[i].display();
            }
        }
    }

    vector<Message> searchMessages(string keyword) const {
        vector<Message> result;
        for (size_t i = 0; i < messages.size(); ++i) {
            if (messages[i].getContent().find(keyword) != string::npos) {
                result.push_back(messages[i]);
            }
        }
        return result;
    }

    bool isParticipant(const string& username) const {
        return find(participants.begin(), participants.end(), username) != participants.end();
    }

    string getChatName() const { return chatName; }

    vector<Message>& getMessages() { return messages; }
};

// ========================
//     PRIVATE CHAT CLASS
// ========================
class PrivateChat : public Chat {
private:
    string user1;
    string user2;

public:
    PrivateChat(string u1, string u2) {
        user1 = u1;
        user2 = u2;
        participants.push_back(user1);
        participants.push_back(user2);
        chatName = "Chat between " + user1 + " and " + user2;
    }

    void displayChat() const override {
        cout << "\n=========================================\n";
        cout << chatName << endl;
        cout << "Participants: " << user1 << " , " << user2 << endl;
        cout << "=========================================\n";

        if (messages.empty()) {
            cout << "No messages yet.\n";
        } else {
            for (size_t i = 0; i < messages.size(); ++i) {
                cout << i << ". ";
                messages[i].display();
            }
        }
        cout << "=========================================\n";
    }

    void showTypingIndicator(const string& username) const {
        if (username == user1 || username == user2) {
            cout << username << " is typing..." << endl;
        }
    }
};

// ========================
//      GROUP CHAT CLASS
// ========================
class GroupChat : public Chat {
private:
    vector<string> admins;
    string description;
    vector<string> joinRequests;

public:
    GroupChat(vector<string> users, string name, string creator) {
        chatName = name;
        participants = users;
        description = "";

        // Make sure creator is in participants
        if (find(participants.begin(), participants.end(), creator) == participants.end()) {
            participants.push_back(creator);
        }
        admins.push_back(creator);

        if (chatName.empty() || participants.size() < 2) {
            cout << "Error: Group must have a name and at least two participants.\n";
            chatName = "";
            participants.clear();
            admins.clear();
        }
    }

    void addAdmin(string newAdmin) {
        if (isParticipant(newAdmin) && !isAdmin(newAdmin)) {
            admins.push_back(newAdmin);
        }
    }

    bool removeParticipant(const string& admin, const string& userToRemove) {
        if (!isAdmin(admin)) return false;

        auto it = find(participants.begin(), participants.end(), userToRemove);
        if (it == participants.end()) return false;

        participants.erase(it);

        // Also remove from admins if present
        auto ait = find(admins.begin(), admins.end(), userToRemove);
        if (ait != admins.end()) {
            admins.erase(ait);
        }
        return true;
    }

    bool isAdmin(string username) const {
        return find(admins.begin(), admins.end(), username) != admins.end();
    }

    bool isParticipant(string username) const {
        return find(participants.begin(), participants.end(), username) != participants.end();
    }

    void setDescription(string desc) {
        description = desc;
    }

    void displayChat() const override {
        cout << "\n========== Group: " << chatName << " ==========\n";
        if (!description.empty()) {
            cout << "Description: " << description << endl;
        }

        cout << "Admins: ";
        for (size_t i = 0; i < admins.size(); ++i) {
            cout << admins[i];
            if (i + 1 < admins.size()) cout << ", ";
        }
        cout << endl;

        cout << "Participants: ";
        for (size_t i = 0; i < participants.size(); ++i) {
            cout << participants[i];
            if (i + 1 < participants.size()) cout << ", ";
        }
        cout << endl;

        cout << "Messages:\n";
        if (messages.empty()) {
            cout << "(No messages yet)\n";
        } else {
            for (size_t i = 0; i < messages.size(); ++i) {
                cout << i << ". ";
                messages[i].display();
            }
        }
        cout << "=========================================\n";
    }

    void sendJoinRequest(const string& username) {
        if (!isParticipant(username)) {
            joinRequests.push_back(username);
            cout << username << " has requested to join the group.\n";
        } else {
            cout << "You are already a participant.\n";
        }
    }
};

// ========================
//    WHATSAPP APP CLASS
// ========================
class WhatsApp {
private:
    vector<User> users;
    vector<Chat*> chats;
    int currentUserIndex;

    int findUserIndex(string username) const {
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i].getUsername() == username) {
                return (int)i;
            }
        }
        return -1;
    }

    bool isLoggedIn() const {
        return currentUserIndex != -1;
    }

    string getCurrentUsername() const {
        if (isLoggedIn()) {
            return users[currentUserIndex].getUsername();
        }
        return "";
    }

public:
    WhatsApp() : currentUserIndex(-1) {}

    ~WhatsApp() {
        for (Chat* c : chats) {
            delete c;
        }
        chats.clear();
    }

    void signUp() {
        string username, password, phone;

        cout << "Enter username: ";
        cin >> username;

        if (findUserIndex(username) != -1) {
            cout << "Username already exists!\n";
            return;
        }

        cout << "Enter password: ";
        password = getHiddenPassword();

        if (password.length() < 6) {
            cout << "Password must be at least 6 characters!\n";
            return;
        }

        cout << "Enter phone number: ";
        cin >> phone;

        users.push_back(User(username, password, phone));
        cout << "Account created successfully!\n";
    }

    void login() {
        string username, password;

        cout << "Enter username: ";
        cin >> username;

        cout << "Enter password: ";
        password = getHiddenPassword();

        int index = findUserIndex(username);

        if (index == -1) {
            cout << "User not found!\n";
            return;
        }

        if (!users[index].checkPassword(password)) {
            cout << "Incorrect password!\n";
            return;
        }

        currentUserIndex = index;
        users[currentUserIndex].setStatus("Online");
        users[currentUserIndex].updateLastSeen();
        cout << "Login successful!\n";
    }

    void startPrivateChat() {
        if (!isLoggedIn()) {
            cout << "Please login first!\n";
            return;
        }

        string otherUser;
        cout << "Enter username to chat with: ";
        cin >> otherUser;

        if (findUserIndex(otherUser) == -1) {
            cout << "User not found!\n";
            return;
        }

        if (otherUser == getCurrentUsername()) {
            cout << "You cannot chat with yourself!\n";
            return;
        }

        Chat* newChat = new PrivateChat(getCurrentUsername(), otherUser);
        chats.push_back(newChat);
        cout << "Private chat created successfully!\n";
    }

    void createGroup() {
        if (!isLoggedIn()) {
            cout << "Please login first!\n";
            return;
        }

        string groupName;
        int numberOfUsers;

        cout << "Enter group name: ";
        cin >> groupName;

        cout << "How many participants (excluding you)? ";
        cin >> numberOfUsers;

        vector<string> members;
        members.push_back(getCurrentUsername());

        for (int i = 0; i < numberOfUsers; i++) {
            string username;
            cout << "Enter username " << i + 1 << ": ";
            cin >> username;

            if (findUserIndex(username) == -1) {
                cout << "User " << username << " not found.\n";
                continue;
            }
            if (username == getCurrentUsername()) {
                cout << "You are already in the group.\n";
                continue;
            }
            members.push_back(username);
        }

        if (members.size() < 2) {
            cout << "Error: Group needs at least 2 participants.\n";
            return;
        }

        Chat* newGroup = new GroupChat(members, groupName, getCurrentUsername());
        chats.push_back(newGroup);
        cout << "Group created successfully!\n";
    }

    void viewChats() {
        if (!isLoggedIn()) {
            cout << "Please login first!\n";
            return;
        }

        string me = getCurrentUsername();
        vector<int> myChatIndexes;

        cout << "\n===== Your Chats =====\n";
        int displayNum = 1;

        for (size_t i = 0; i < chats.size(); ++i) {
            if (chats[i]->isParticipant(me)) {
                cout << displayNum << ". ";
                chats[i]->displayChat();
                myChatIndexes.push_back((int)i);
                displayNum++;
            }
        }

        if (myChatIndexes.empty()) {
            cout << "No chats available.\n";
            return;
        }

        cout << "\nEnter chat number to open (0 to go back): ";
        int chatIndex;
        cin >> chatIndex;

        if (chatIndex <= 0 || chatIndex > (int)myChatIndexes.size()) {
            return;
        }

        Chat* selected = chats[myChatIndexes[chatIndex - 1]];

        // ========== Chat Menu ==========
        while (true) {
            cout << "\n";
            cout << "1. Send Message\n";
            cout << "2. Delete Message\n";
            cout << "3. Search Message\n";
            cout << "4. Reply Message\n";
            cout << "5. Group Admin Actions\n";
            cout << "6. Show Typing Indicator\n";
            cout << "7. Back\n";
            cout << "Choice: ";

            int choice;
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid Input\n";
                continue;
            }

            switch (choice) {
            case 1:
                sendMessage(selected);
                break;
            case 2:
                deleteMessage(selected);
                break;
            case 3:
                searchMessage(selected);
                break;
            case 4:
                replyMessage(selected);
                break;
            case 5: {
                GroupChat* gc = dynamic_cast<GroupChat*>(selected);
                if (gc == nullptr) {
                    cout << "This option is only available for Group Chats.\n";
                    break;
                }

                cout << "\n--- Group Admin Menu ---\n";
                cout << "1. Add Admin\n";
                cout << "2. Remove Participant\n";
                cout << "3. Set Description\n";
                cout << "4. Send Join Request\n";
                cout << "5. Back\n";
                cout << "Choice: ";

                int adminChoice;
                cin >> adminChoice;

                if (adminChoice == 1) {
                    string newAdmin;
                    cout << "Enter username to make admin: ";
                    cin >> newAdmin;
                    gc->addAdmin(newAdmin);
                    cout << "Done (if the user is a participant).\n";
                }
                else if (adminChoice == 2) {
                    string userToRemove;
                    cout << "Enter username to remove: ";
                    cin >> userToRemove;
                    if (gc->removeParticipant(getCurrentUsername(), userToRemove))
                        cout << "Participant removed successfully.\n";
                    else
                        cout << "Failed. You are not admin or user not found.\n";
                }
                else if (adminChoice == 3) {
                    string desc;
                    cout << "Enter new description: ";
                    cin.ignore();
                    getline(cin, desc);
                    gc->setDescription(desc);
                    cout << "Description updated.\n";
                }
                else if (adminChoice == 4) {
                    gc->sendJoinRequest(getCurrentUsername());
                }
                break;
            }
            case 6: {
                PrivateChat* pc = dynamic_cast<PrivateChat*>(selected);
                if (pc != nullptr) {
                    pc->showTypingIndicator(getCurrentUsername());
                } else {
                    cout << "Typing indicator is only available in Private Chats.\n";
                }
                break;
            }
            case 7:
                return;
            default:
                cout << "Invalid Choice\n";
            }
        }
    }

    void logout() {
        if (isLoggedIn()) {
            users[currentUserIndex].setStatus("Offline");
            users[currentUserIndex].updateLastSeen();
            currentUserIndex = -1;
            cout << "Logged out successfully!\n";
        }
    }

    void sendMessage(Chat* chat) {
        string text;
        cout << "Enter message: ";
        cin.ignore();
        getline(cin, text);

        Message msg(getCurrentUsername(), text);
        chat->addMessage(msg);
        cout << "Message sent.\n";
    }

    void deleteMessage(Chat* chat) {
        int index;
        cout << "Enter message index: ";
        cin >> index;

        if (chat->deleteMessage(index, getCurrentUsername()))
            cout << "Message deleted.\n";
        else
            cout << "Cannot delete message.\n";
    }

    void searchMessage(Chat* chat) {
        string word;
        cout << "Enter keyword: ";
        cin >> word;

        vector<Message> result = chat->searchMessages(word);

        if (result.empty()) {
            cout << "No messages found.\n";
            return;
        }

        for (auto& m : result) {
            m.display();
        }
    }

    void replyMessage(Chat* chat)
    {
        int index;

        cout << "Reply to message index: ";  

        cin >> index;  

        if(index < 0 || index >= chat->searchMessages("").size())  
        {  
            cout << "Invalid index.\n";  
            return;  
        }
        else{
        chat->searchMessages("")[index].display();
        Message* replyTo = &chat->searchMessages("")[index];
        string text;  

        cout << "Enter reply: ";  

        cin.ignore();  
        getline(cin,text);  

        Message msg(getCurrentUsername(), text);  

        msg.setReplyTo(replyTo);  

        chat->addMessage(msg);  

        cout << "Reply sent.\n";
        }

    }

    void run() {
        while (true) {
            if (!isLoggedIn()) {
                cout << "\n1. Login\n2. Sign Up\n3. Exit\nChoice: ";
                int choice;
                cin >> choice;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid Input\n";
                    continue;
                }

                if (choice == 1) login();
                else if (choice == 2) signUp();
                else if (choice == 3) break;
                else cout << "Invalid Choice\n";
            }
            else {
                cout << "\n1. Start Private Chat\n2. Create Group\n3. View Chats\n4. Logout\nChoice: ";
                int choice;
                cin >> choice;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid Input\n";
                    continue;
                }

                if (choice == 1) startPrivateChat();
                else if (choice == 2) createGroup();
                else if (choice == 3) viewChats();
                else if (choice == 4) logout();
                else cout << "Invalid Choice\n";
            }
        }
    }
};

// ========================
//          MAIN
// ========================
int main() {
    WhatsApp whatsapp;
    whatsapp.run();
    return 0;
}
