#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Video{
    string title;
    int likes;
    int comments;
    int saves;
    int shares;
    int watchTime;
    int score;
};

vector<Video*> videos;

void printHeap(){
    for (int i=0; i<videos.size(); i++){
        cout <<videos[i]->title <<" "<<videos[i]->score<<endl;
    }
    cout << endl;
}

int calcScore(int likes, int comments, int saves, int shares, int watchTime){
    return (likes * 1 + comments * 3 + saves * 4 + shares * 5 + watchTime * 100);
}

void swap(int idx, int parentIdx){
    Video* temp = videos[idx];
    // cout << "before "<<videos[idx]->score <<" "<<videos[parentIdx]->score<<endl;
    
    videos[idx] = videos[parentIdx];
    videos[parentIdx] = temp;

    // cout <<"after "<< videos[idx]->score <<" "<<videos[parentIdx]->score<<endl;
}

void heapifyUp(int idx){
    while (idx > 0){
        int parentIdx = floor((idx-1)/2);
        if (videos[idx]->score > videos[parentIdx]->score){
            swap(idx, parentIdx);
            idx = parentIdx;
        } else {
            break;
        }
        // cout <<endl<<videos[idx]->score<<" "<<videos[parentIdx]->score; 
    }
}

void removeVideo(){
    videos[0] = videos[videos.size()-1];

    printHeap();

    //hepify down
 
}

void createContent(string title, int likes, int comments, int saves, int shares, int watchTime){
    
    Video* newContent = new Video();
    newContent->title = title;
    newContent->likes = likes;
    newContent->comments = comments;
    newContent->saves = saves;
    newContent->shares = shares;
    newContent->watchTime = watchTime;
    newContent->score = calcScore(likes, comments, saves, shares, watchTime);
    
    videos.push_back(newContent);

    heapifyUp(videos.size()-1);
}

int main() {
    createContent("Meme",45,55,23,66,567);
    createContent("Podcast dr. Tirta",54,58,232,69,597);
    createContent("Room Tour",49,58,232,69,597);
    createContent("Prank",49,58,32,69,597);
    createContent("Prank 007",49,60,32,69,597);
    createContent("Still",53,58,232,69,599);
    createContent("Still 100",53,58,232,69,600);
    
    cout << videos.size()<< endl;
    
    printHeap();
    
    //menghapus
    removeVideo();

    return 0;   
}