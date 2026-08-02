#include <iostream>
#include <vector>
#include <string>
#include <ctime>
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
    User() {
        // TODO: Implement default constructor
    }

    User(string uname, string pwd, string phone) {
        // TODO: Implement parameterized constructor
    }

    string getUsername() const {
        // TODO: Implement getter
        return "";
    }

    string getPhoneNumber() const {
        // TODO: Implement getter
        return "";
    }

    string getStatus() const {
        // TODO: Implement getter
        return "";
    }

    string getLastSeen() const {
        // TODO: Implement getter
        return "";
    }

    void setStatus(string newStatus) {
        // TODO: Implement setter
    }

    void setPhoneNumber(string phone) {
        // TODO: Implement setter
    }

    void updateLastSeen() {
        // TODO: Implement last seen update
    }

    bool checkPassword(string pwd) const {
        // TODO: Implement password check
        return false;
    }

    void changePassword(string newPwd) {
        // TODO: Implement password change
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
    }

    Chat(vector<string> users, string name) {
        // TODO: Implement parameterized constructor
    }

    void addMessage(const Message& msg) {
        // TODO: Implement message addition
    }

    bool deleteMessage(int index, const string& username) {
        // TODO: Implement message deletion
        return false;
    }

    virtual void displayChat() const {
        // TODO: Implement chat display
    }

    vector<Message> searchMessages(string keyword) const {
        // TODO: Implement message search
        return {};
    }

    void exportToFile(const string& filename) const {
        // TODO: Implement export to file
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
    PrivateChat(string u1, string u2) {
        // TODO: Implement constructor
    }

    void displayChat() const override {
        // TODO: Implement private chat display
    }

    void showTypingIndicator(const string& username) const {
        // TODO: Implement typing indicator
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
        // TODO: Implement user search
        return -1;
    }

    bool isLoggedIn() const {
        // TODO: Implement login check
        return false;
    }

    string getCurrentUsername() const {
        // TODO: Implement get current user
        return "";
    }

public:
    WhatsApp() : currentUserIndex(-1) {}

    void signUp() {
        // TODO: Implement user registration
    }

    void login() {
        // TODO: Implement user login
    }

    void startPrivateChat() {
        // TODO: Implement private chat creation
    }

    void createGroup() {
        // TODO: Implement group creation
    }

    void viewChats() const {
        // TODO: Implement chat viewing
    }

    void logout() {
        // TODO: Implement logout
    }

    void run() {
        while (true) {
            if (!isLoggedIn()) {
                cout << "\n1. Login\n2. Sign Up\n3. Exit\nChoice: ";
                int choice;
                cin >> choice;

                if (choice == 1) login();
                else if (choice == 2) signUp();
                else if (choice == 3) break;
            }
            else {
                cout << "\n1. Start Private Chat\n2. Create Group\n3. View Chats\n4. Logout\nChoice: ";
                int choice;
                cin >> choice;

                if (choice == 1) startPrivateChat();
                else if (choice == 2) createGroup();
                else if (choice == 3) viewChats();
                else if (choice == 4) logout();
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
