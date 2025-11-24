#include "pch.h"
using namespace System;
using namespace System::Collections::Generic;

public ref class MediaItem abstract {
public:
    String^ Title;
    double Duration;
    int Year;

    MediaItem(String^ t, double d, int y) {
        Title = t;
        Duration = d;
        Year = y;
    }

    virtual void Play() abstract;
};

public ref class Song sealed : public MediaItem {
public:
    String^ Artist;

    Song(String^ t, String^ a, double d, int y)
        : MediaItem(t, d, y) {
        Artist = a;
    }

    virtual void Play() override {
        Console::WriteLine("Playing song: " + Artist + " - " + Title);
    }
};

public ref class Movie sealed : public MediaItem {
public:
    String^ Director;

    Movie(String^ t, String^ d, double len, int y)
        : MediaItem(t, len, y) {
        Director = d;
    }

    virtual void Play() override {
        Console::WriteLine("Playing movie: " + Title);
    }
};

public ref class Playlist {
public:
    String^ Name;
    List<MediaItem^>^ Items;

    Playlist(String^ n) {
        Name = n;
        Items = gcnew List<MediaItem^>();
    }

    void Add(MediaItem^ m) {
        Items->Add(m);
    }

    void PlayAll() {
        Console::WriteLine("\nPlaying: " + Name);
        for each (MediaItem ^ m in Items)
            m->Play();
    }

    void Show() {
        Console::WriteLine("\n" + Name + " (" + Items->Count + " items):");
        for each (MediaItem ^ m in Items)
            Console::WriteLine("  " + m->Title + " - " + m->Duration + "min");
    }

    double TotalTime() {
        double total = 0;
        for each (MediaItem ^ m in Items)
            total += m->Duration;
        return total;
    }

  
    void ShowSongsByArtist(String^ artist) {
        Console::WriteLine("\nSongs by " + artist + ":");
        for each (MediaItem ^ m in Items) {
            Song^ song = dynamic_cast<Song^>(m);
            if (song != nullptr && song->Artist->ToLower()->Contains(artist->ToLower())) {
                Console::WriteLine("  " + song->Title + " - " + song->Artist);
            }
        }
    }
    void SortByDuration() {
        for (int i = 0; i < Items->Count - 1; i++) {
            for (int j = i + 1; j < Items->Count; j++) {
                if (Items[i]->Duration > Items[j]->Duration) {
                    MediaItem^ temp = Items[i];
                    Items[i] = Items[j];
                    Items[j] = temp;
                }
            }
        }
    }
};

int main() {
    List<MediaItem^>^ library = gcnew List<MediaItem^>();

    Console::WriteLine(" MEDIA LIBRARY");

   
    for (int i = 1; i <=2; i++) {
        Console::WriteLine("\n--- Item " + i + " ---");
        Console::WriteLine("1=Song, 2=Movie");
        int choice = Int32::Parse(Console::ReadLine());

        Console::Write("Title: ");
        String^ title = Console::ReadLine();
        Console::Write("Duration: ");
        double duration = Double::Parse(Console::ReadLine());
        Console::Write("Year: ");
        int year = Int32::Parse(Console::ReadLine());

        if (choice == 1) {
            Console::Write("Artist: ");
            String^ artist = Console::ReadLine();
            library->Add(gcnew Song(title, artist, duration, year));
        }
        else {
            Console::Write("Director: ");
            String^ director = Console::ReadLine();
            library->Add(gcnew Movie(title, director, duration, year));
        }
    }

    
    Playlist^ myPlaylist = gcnew Playlist("My Playlist");
    for each (MediaItem ^ m in library)
        myPlaylist->Add(m);

    
    Console::WriteLine("\n original");
    myPlaylist->Show();
    Console::WriteLine("Total time: " + myPlaylist->TotalTime() + "min");

   
    Console::WriteLine("\nsort duration");
    myPlaylist->SortByDuration();
    myPlaylist->Show();

    Console::WriteLine("\nfilter");
    Console::Write("Enter artist to filter: ");
    String^ artistFilter = Console::ReadLine();
    myPlaylist->ShowSongsByArtist(artistFilter);

    Console::WriteLine("\nRepeat");
    myPlaylist->PlayAll();

    Console::WriteLine("\nPress any key to exit...");
    Console::ReadKey();
    return 0;
}