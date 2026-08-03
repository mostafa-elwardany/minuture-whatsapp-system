#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>

using namespace std;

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
    // 1. Default constructor
    User() {
        username = "";
        password = "";
        phoneNumber = "";
        status = "Offline";          // قيمة افتراضية منطقية
        updateLastSeen();            // يضع الوقت الحالي
    }

    // 2. Parameterized constructor
    User(string uname, string pwd, string phone) {
        username = uname;
        password = pwd;
        phoneNumber = phone;
        status = "Online";           // عند إنشاء الحساب يكون أونلاين
        updateLastSeen();            // يضع الوقت الحالي
    }

    // Getters
    string getUsername() const {
        return username;
    }

    string getPhoneNumber() const {
        return phoneNumber;
    }

    string getStatus() const {
        return status;
    }

    string getLastSeen() const {
        return lastSeen;
    }

    // Setters
    void setStatus(string newStatus) {
        status = newStatus;
    }

    void setPhoneNumber(string phone) {
        phoneNumber = phone;
    }

    // تحديث آخر ظهور باستخدام <ctime>
    void updateLastSeen() {
        time_t now = time(0);
        char* dt = ctime(&now);
        lastSeen = string(dt);
        // إزالة الـ newline اللي بيضيفه ctime
        if (!lastSeen.empty() && lastSeen.back() == '\n') {
            lastSeen.pop_back();
        }
    }

    // التحقق من كلمة المرور
    bool checkPassword(string pwd) const {
        return password == pwd;
    }

    // تغيير كلمة المرور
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

        status = "sent";

        replyTo = nullptr;
    }

    string getContent() const {
        return content;
    }

    string getSender() const {
        return sender;
    }

    string getTimestamp() const {
        return timestamp;
    }

    string getStatus() const {
        return status;
    }

    Message* getReplyTo() const {
        return replyTo;
    }

    void setStatus(string newStatus) {
        status = newStatus;
    }

    void setReplyTo(Message* msg) {
        replyTo = msg;
    }

    void updateTimestamp() {
        time_t now = time(0);
        timestamp = ctime(&now);
    }

    void display() const {
        if(replyTo != nullptr) {
            cout << "Replying to: " << replyTo->getSender() << ":" << replyTo->getContent() << endl;
        }
        cout << "[" << timestamp << "] " << sender << ": " << content << " (" << status << ")" << endl;
    }

    void addEmoji(string emojiCode){
        // TODO: Implement emoji support
        if(emojiCode.empty() || emojiCode.length() < 2){//to check if the emoji code is valid
            return;
        }
        string replacement = "";
        if(emojiCode == ":)") {
            replacement = "😊";
        } else if(emojiCode == ":(") {
            replacement = "☹️";
        } else if(emojiCode == ":D") {
            replacement = "😄";
        } else if(emojiCode == "<3") {
            replacement = "❤️";
        } else if(emojiCode == ":thumbsup:") {
            replacement = "👍";
        } else {
            return; // Invalid emoji code
        }
        int index = content.find(emojiCode);
        while(index != string::npos) {
            content.replace(index, emojiCode.length(), replacement);
            index = content.find(emojiCode, index + replacement.length());
        }
        return;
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
        // TODO: Implement default constructor
        chatName = "";
        messages.reserve(100);  // Prevents reallocatiion for the first 100 messages
    }

    Chat(vector<string> users, string name) {
        // TODO: Implement parameterized constructor
        participants = users;
        chatName = name;
    }

    void addMessage(const Message& msg) {
        // TODO: Implement message addition
        messages.push_back(msg);
    }

    bool deleteMessage(int index, const string& username) {
    // Edge Case: Validate bounds (0 <= index < messages.size())
    if (index >= 0 && index < (int)messages.size()) {

        // Edge Case: Check if the user is the sender of the message
        if (messages[index].getSender() == username) {

            // Get the memory address of the message about to be deleted
            Message* msgToDelete = &messages[index];

            // Edge Case: Clear or null out replyTo references when the target message is deleted
            for (int i = 0; i < (int)messages.size(); i++) {
                if (messages[i].getReplyTo() == msgToDelete) {
                    messages[i].setReplyTo(nullptr);
                }
            }

            // Erase the message safely after nulling out references
            messages.erase(messages.begin() + index);

            return true;
        }
    }

    return false;
}

    virtual void displayChat() const {
        // TODO: Implement chat display
         if (messages.empty())
            cout << "(No messages yet)" << endl;
        else
        {
            cout<<"Messages:"<<endl;
            for(int i=0; i<messages.size(); i++)
            {
                messages[i].display();
            }
            cout << endl;


        }
    }

    vector<Message> searchMessages(string keyword) const {
        // TODO: Implement message search
        vector <Message> result;
        for (int i = 0; i < messages.size(); i++)
        {
            if (messages[i].getContent().find(keyword) != string::npos)
            {
                result.push_back(messages[i]);
            }
        }
        return result;
    }

    void exportToFile(const string& filename) const {
        // TODO: Implement export to file
        ofstream file(filename);

        if (!file.is_open()) {
            cout << "[!] Could not open file: " << filename << endl;
            return;
        }

        file << "Index,Sender,Message,Timestamp,Status,ReplyTo\n";

        for (int i = 0; i < (int)messages.size(); i++) {

            string content = messages[i].getContent();
            string timestamp = messages[i].getTimestamp();

            file << i << ",";
            file << "\"" << messages[i].getSender()  << "\",";
            file << "\"" << content                   << "\",";
            file << "\"" << timestamp                 << "\",";
            file << "\"" << messages[i].getStatus()   << "\",";

            if (messages[i].getReplyTo() != nullptr)
                file << "\"" << messages[i].getReplyTo()->getSender() << "\"";
            else
                file << "\"\"";

            file << "\n";
        }

        file.close();
        cout << "[✓] Chat exported to " << filename << endl;
    }
};

// ========================
//     PRIVATE CHAT CLASS
// ========================
class PrivateChat : public Chat {
private:
    string user1;
    string user2;

public:
    PrivateChat(string u1, string u2)
    {
        user1 = u1;
        user2 = u2;

        participants.push_back(user1);
        participants.push_back(user2);

        chatName = "Chat between " + user1 + " and " + user2;
    }

    void displayChat() const override
    {
        cout << "\n=========================================\n";
        cout << chatName << endl;
        cout << "Participants: " << user1 << " , " << user2 << endl;
        cout << "=========================================\n";

        if (messages.empty())
        {
            cout << "No messages yet.\n";
        }
        else
        {
            for (const auto& msg : messages)
            {
                msg.display();
            }
        }

        cout << "=========================================\n";
    }

    void showTypingIndicator(const string& username) const
    {
        if (username == user1 || username == user2)
        {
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
        // TODO: Implement constructor
        chatName = name;
        participants = users;
        admins.push_back(creator);
        bool isfound = false;
        for (int i = 0; i < participants.size(); i++)
            {
                if (participants[i] == creator)
                    { isfound = true;
                    break;
                    }

            }
        if (isfound == false)
            {participants.push_back(creator);}

        if (chatName == "" || participants.size() < 2)
        {
            cout << "Error: Group must have a name and at least two participants. " << endl;
            chatName = "";
            participants.clear();
            admins.clear();
        }

    }

    void addAdmin(string newAdmin) {
        // TODO: Implement add admin
        admins.push_back(newAdmin);

    }

    bool removeParticipant(const string& admin, const string& userToRemove) {
        // TODO: Implement remove participant
        if(!isAdmin(admin) ){ return false;}
        for(int i = 0; i < participants.size(); i++)
            {
                if(participants[i] == userToRemove)
                    {
                        participants[i] = participants.back();
                        participants.pop_back();
                        return true;

                    }
            }
        return false;
    }

    bool isAdmin(string username) const {
        // TODO: Implement admin check
        for (int i = 0 ; i < admins.size(); i++)
            {
                if (admins[i] == username){return true;}
            }
        return false;
    }

    bool isParticipant(string username) const {
        // TODO: Implement participant check
        for(int i = 0 ; i < participants.size(); i++)
            {
                if (participants[i] == username){return true;}
            }
        return false;
    }

    void setDescription(string desc) {
        // TODO: Implement set description
        description = desc;
    }

    void displayChat() const override {
        // TODO: Implement group chat display
        cout << "Admins: \n";
        for(int i = 0; i < admins.size(); i++)
            {
                cout << admins[i] << endl;
            }
        cout << "Participants: \n";
        for(int i = 0; i < participants.size(); i++)
            {
                cout << participants[i] << endl;
            }
        cout << "Messages: \n";
        for (int i = 0; i < messages.size(); i++)
            {
                messages[i].display();
            }
    }

    void sendJoinRequest(const string& username) {
        // TODO: Implement join request
        if (!isParticipant(username))
            {
                joinRequests.push_back(username);
                cout << username << " has requested to join the group." << endl;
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
    for (int i = 0; i < users.size(); i++) {
        if (users[i].getUsername() == username) {
            return i;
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
    for (Chat* chat : chats) {
        delete chat;
    }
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
    cin >> password;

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
    cin >> password;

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

    int index = findUserIndex(otherUser);

    if (index == -1) {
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

    if (members.size() < 3)
{
    cout << "Group must contain at least 2 other participants.\n";
    return;
}

    Chat* newGroup = new GroupChat(members, groupName, getCurrentUsername());
    chats.push_back(newGroup);

    cout << "Group created successfully!\n";
}

    void viewChats() const {
    if (!isLoggedIn()) {
        cout << "Please login first!\n";
        return;
    }

    if (chats.empty()) {
        cout << "No chats available.\n";
        return;
    }

    cout << "\n===== Your Chats =====\n";

    for (int i = 0; i < chats.size(); i++) {
        cout << "\nChat " << i + 1 << ":\n";
        chats[i]->displayChat();
    }
}

    void logout() {
    if (isLoggedIn()) {
        users[currentUserIndex].updateLastSeen();
        currentUserIndex = -1;
        cout << "Logged out successfully!\n";
    }
}

    void run() {
        while (true) {
            if (!isLoggedIn()) {
                cout << "\n1. Login\n2. Sign Up\n3. Exit\nChoice: ";
                int choice;

cin >> choice;

if (cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid Input\n";
    continue;
}

         if (choice == 1)
    login();
else if (choice == 2)
    signUp();
else if (choice == 3)
    break;
else
    cout << "Invalid Choice\n";    
            }
            else {
                cout << "\n1. Start Private Chat\n2. Create Group\n3. View Chats\n4. Logout\nChoice: ";
                int choice;

cin >> choice;

if (cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid Input\n";
    continue;
}

                if(choice == 1)
    startPrivateChat();
else if(choice == 2)
    createGroup();
else if(choice == 3)
    viewChats();
else if(choice == 4)
    logout();
else
    cout << "Invalid Choice\n";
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
