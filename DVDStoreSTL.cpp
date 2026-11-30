
#include <iostream>
#include <fstream>
#include <string>
#include "videoType.h"
#include "videoLinkedListType.h"

using namespace std;

void loadVideoData(ifstream& infile, videoListType& videoList);
void showMenu();
void processMenu(videoListType& videoList);

int main()
{
    videoListType videoList;
    ifstream infile;

    infile.open("videoDat.txt");

    if (!infile)
    {
        cout << "Error: Cannot open videoDat.txt." << endl;
        cout << "Make sure the file is in the project folder." << endl;
        return 1;
    }

    loadVideoData(infile, videoList);
    infile.close();

    cout << "Welcome to the DVD Store!" << endl;

    processMenu(videoList);

    return 0;
}

void loadVideoData(ifstream& infile, videoListType& videoList)
{
    string title;
    string star1;
    string star2;
    string producer;
    string director;
    string productionCo;
    int copiesInStock;

    while (getline(infile, title))
    {
        if (title.empty())
            continue;

        getline(infile, star1);
        getline(infile, star2);
        getline(infile, producer);
        getline(infile, director);
        getline(infile, productionCo);

        if (!(infile >> copiesInStock))
            break;

        infile.ignore(1000, '\n');

        videoType newVideo(
            title,
            star1,
            star2,
            producer,
            director,
            productionCo,
            copiesInStock
        );

        videoList.insert(newVideo);
    }
}

void showMenu()
{
    cout << "\n========== DVD STORE MENU ==========" << endl;
    cout << "1. Print all video information" << endl;
    cout << "2. Print all video titles" << endl;
    cout << "3. Check if a video is in the store" << endl;
    cout << "4. Check if a video is available" << endl;
    cout << "5. Check out a video" << endl;
    cout << "6. Check in a video" << endl;
    cout << "7. Update the number of copies in stock" << endl;
    cout << "8. Set the number of copies in stock" << endl;
    cout << "9. Check videos currently in stock" << endl;
    cout << "10. Exit" << endl;
    cout << "====================================" << endl;
    cout << "Enter your choice: ";
}

void processMenu(videoListType& videoList)
{
    int choice;
    string title;
    int number;

    do
    {
        showMenu();
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice)
        {
        case 1:
            cout << "\nAll Video Information:" << endl;
            videoList.print();
            break;

        case 2:
            cout << "\nVideo Titles:" << endl;
            videoList.videoPrintTitle();
            break;

        case 3:
            cout << "Enter the video title: ";
            getline(cin, title);

            if (videoList.videoSearch(title))
                cout << title << " is in the store." << endl;
            else
                cout << title << " is not in the store." << endl;
            break;

        case 4:
            cout << "Enter the video title: ";
            getline(cin, title);

            if (videoList.isVideoAvailable(title))
                cout << title << " is available." << endl;
            else
                cout << title << " is not available." << endl;
            break;

        case 5:
            cout << "Enter the video title to check out: ";
            getline(cin, title);

            videoList.videoCheckOut(title);
            break;

        case 6:
            cout << "Enter the video title to check in: ";
            getline(cin, title);

            videoList.videoCheckIn(title);
            break;

        case 7:
            cout << "Enter the video title: ";
            getline(cin, title);

            cout << "Enter the number to add (use a negative number to subtract): ";
            cin >> number;
            cin.ignore(1000, '\n');

            videoList.videoUpdateInStock(title, number);
            break;

        case 8:
            cout << "Enter the video title: ";
            getline(cin, title);

            cout << "Enter the new number of copies: ";
            cin >> number;
            cin.ignore(1000, '\n');

            if (number < 0)
                cout << "The number of copies cannot be negative." << endl;
            else
                videoList.videoSetCopiesInStock(title, number);
            break;

        case 9:
            videoList.videoCheckInStock();
            break;

        case 10:
            cout << "Thank you for visiting the DVD Store!" << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 10);
}
