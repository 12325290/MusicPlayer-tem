#include <iostream>
#include <unordered_map>
#include <stack>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

// ---------------- SONG NODE ----------------
struct Song {
    string name;
    Song* prev;
    Song* next;

    Song(string n) {
        name = n;
        prev = next = NULL;
    }
};

// ---------------- MUSIC PLAYER ----------------
class MusicPlayer {
    Song* head;
    Song* current;

    unordered_map<string, Song*> songMap;
    stack<string> history;
    queue<string> nextQueue;

public:
    MusicPlayer() {
        head = current = NULL;
    }

    // Add Song
    void addSong(string name) {
        Song* newSong = new Song(name);

        if (!head) {
            head = current = newSong;
        } else {
            Song* temp = head;
            while (temp->next)
                temp = temp->next;

            temp->next = newSong;
            newSong->prev = temp;
        }

        songMap[name] = newSong;
        cout << "Song added: " << name << endl;
    }

    // Play Song
    void play() {
        if (current) {
            cout << "Playing: " << current->name << endl;
            history.push(current->name);
        } else {
            cout << "No song available\n";
        }
    }

    // Next Song
    void next() {
        if (!nextQueue.empty()) {
            string nextSong = nextQueue.front();
            nextQueue.pop();
            current = songMap[nextSong];
        } else if (current && current->next) {
            current = current->next;
        } else {
            cout << "No next song\n";
            return;
        }
        play();
    }

    // Previous Song
    void prev() {
        if (!history.empty()) {
            history.pop(); // remove current
            if (!history.empty()) {
                current = songMap[history.top()];
                cout << "Playing: " << current->name << endl;
            }
        } else {
            cout << "No previous song\n";
        }
    }

    // Delete Song
    void deleteSong(string name) {
        if (songMap.find(name) == songMap.end()) {
            cout << "Song not found\n";
            return;
        }

        Song* temp = songMap[name];

        if (temp->prev) temp->prev->next = temp->next;
        if (temp->next) temp->next->prev = temp->prev;

        if (temp == head) head = temp->next;

        delete temp;
        songMap.erase(name);

        cout << "Deleted: " << name << endl;
    }

    // Display Playlist
    void display() {
        Song* temp = head;
        cout << "Playlist:\n";
        while (temp) {
            cout << temp->name << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    // Search Song
    void search(string name) {
        if (songMap.find(name) != songMap.end())
            cout << "Song found: " << name << endl;
        else
            cout << "Not found\n";
    }

    // Add to Queue
    void addToQueue(string name) {
        if (songMap.find(name) != songMap.end()) {
            nextQueue.push(name);
            cout << "Added to queue: " << name << endl;
        }
    }

    // Shuffle
    void shuffle() {
        vector<string> songs;
        for (auto& p : songMap)
            songs.push_back(p.first);

        random_shuffle(songs.begin(), songs.end());

        cout << "Shuffled Playlist:\n";
        for (auto& s : songs)
            cout << s << " ";
        cout << endl;
    }

    // Sort Songs
    void sortSongs() {
        vector<string> songs;
        for (auto& p : songMap)
            songs.push_back(p.first);

        sort(songs.begin(), songs.end());

        cout << "Sorted Playlist:\n";
        for (auto& s : songs)
            cout << s << " ";
        cout << endl;
    }
};

int main() {
    MusicPlayer player;
    int choice;
    string name;

    while (true) {
        cout << "\n1.Add 2.Play 3.Next 4.Prev 5.Delete\n";
        cout << "6.Display 7.Search 8.Queue 9.Shuffle 10.Sort 0.Exit\n";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter song name: ";
            cin >> name;
            player.addSong(name);
            break;

        case 2:
            player.play();
            break;

        case 3:
            player.next();
            break;

        case 4:
            player.prev();
            break;

        case 5:
            cout << "Enter song to delete: ";
            cin >> name;
            player.deleteSong(name);
            break;

        case 6:
            player.display();
            break;

        case 7:
            cout << "Enter song to search: ";
            cin >> name;
            player.search(name);
            break;

        case 8:
            cout << "Enter song for queue: ";
            cin >> name;
            player.addToQueue(name);
            break;

        case 9:
            player.shuffle();
            break;

        case 10:
            player.sortSongs();
            break;

        case 0:
            return 0;
        }
    }
}