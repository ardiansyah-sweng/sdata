# FYP/Trending/Recommendation

Kita akan membuat bagaimana FYP bekerja di TikTok FYP, Instagram Reels, YouTube Trending, Spotify Top Songs, Netlix Videos Trending, hingga Shopee popular product.

---
## Representasi Data
Pada dasarnya *heap* direpresentasikan menggunakan *array*. Namun, sebuah konten yang FYP berasal dari perhitungan skor tersendiri yang dihasilkan dari berbagai kriteria.

Adapun kriteria skor konten dan bobotnya adalah:
1. likes (bobot 1)
2. comments (bobot 3)
3. saves (bobot 4)
4. shares (bobot 5)
5. watch time (bobot 100)
6. score = like * 1 + comments * 3 + saves * 4 + shares * 5 + watch time * 100

Kita bisa lihat bahwa skor konten terdiri dari banyak kriteria, sehingga jika satu objek video langsung dimasukkan ke array maka akan tidak cocok. Oleh karena itu kita akan membuat objek video dalam tipe struct dan pointer tiap objek video akan disimpan ke dalam array. Mengingat jumlah video yang tidak bisa ditentukan jumlahnya, berarti kita akan menggunakan vector sebagai array dinamis. 

```
struct Video{
    likes,
    comments,
    saves,
    shares,
    watchTime,
    score
}
```

```vector <Video*> videos```


---

## Langkah 1. Buat heap kosong
```cpp
#include <iostream>
#include <vector>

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

int main() {
    vector<Video*> videos;

    cout << videos.size();

    return 0;
}
```

### Output
```
0
```
Berarti saat ini array `videos` masih kosong.

---
## Langkah 2. Menambah konten pertama

```cpp
#include <iostream>
#include <vector>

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

int calcScore(int likes, int comments, int saves, int shares, int watchTime){
    return (likes * 1 + comments * 3 + saves * 4 + shares * 5 + watchTime * 100);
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
}

int main() {
    createContent("Meme",45,55,23,66,567);

    cout << videos.size() <<" "<< videos[0]->title << " " << videos[0]->score;

    return 0;
}
```
### Output
`1 0xf2972b0`
Artinya, saat ini di array `videos` ada satu elemen berupa pointer ke objek konten berjudul `Meme` dengan skor `57322`.

Berarti saat ini `Meme` adah konten yang memiliki skor tertinggi, karena hanya baru ada satu konten. Selanjutnya kita akan tambah konten kedua dan membandingkannya dengan konten pertama.

---
## Langkah 3. Menambah konten kedua dan membandingkan

```cpp
int main() {
    createContent("Meme",45,55,23,66,567);
    createContent("Podcast dr. Tirta",54,58,232,69,597);

    cout << videos.size()<< endl;
    
    for (int i=0; i<videos.size(); i++){
        cout <<videos[i]->title <<" "<<videos[i]->score<<endl;
    }
    
    return 0;   
}
```
### Output
```
2
Meme 57332
Podcast dr. Tirta 61201
```

Selanjutnya kita bandingkan skor kedua konten.

