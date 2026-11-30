
#include <iostream>
#include <string>
#include <list>
#include "videoLinkedListType.h"

using namespace std;

list<videoType>::iterator videoListType::searchVideoList(string title)
{
    for (auto location = videoList.begin();
        location != videoList.end(); ++location)
    {
        if (location->checkTitle(title))
            return location;
    }

    return videoList.end();
}

bool videoListType::videoSearch(string title)
{
    return searchVideoList(title) != videoList.end();
}

bool videoListType::isVideoAvailable(string title)
{
    auto location = searchVideoList(title);

    return location != videoList.end() &&
        location->getNoOfCopiesInStock() > 0;
}

void videoListType::videoCheckIn(string title)
{
    auto location = searchVideoList(title);

    if (location != videoList.end())
    {
        location->checkIn();
        cout << "Video checked in successfully." << endl;
    }
    else
    {
        cout << "Video not found." << endl;
    }
}

void videoListType::videoCheckOut(string title)
{
    auto location = searchVideoList(title);

    if (location != videoList.end())
    {
        if (location->getNoOfCopiesInStock() > 0)
        {
            location->checkOut();
            cout << "Video checked out successfully." << endl;
        }
        else
        {
            cout << "Currently out of Stock." << endl;
        }
    }
    else
    {
        cout << "Video not found." << endl;
    }
}

bool videoListType::videoCheckTitle(string title)
{
    return videoSearch(title);
}

void videoListType::videoUpdateInStock(string title, int num)
{
    auto location = searchVideoList(title);

    if (location != videoList.end())
    {
        if (location->getNoOfCopiesInStock() + num >= 0)
            location->updateInStock(num);
        else
            cout << "Stock cannot be negative." << endl;
    }
    else
    {
        cout << "Video not found." << endl;
    }
}

void videoListType::videoSetCopiesInStock(string title, int num)
{
    auto location = searchVideoList(title);

    if (location != videoList.end())
    {
        if (num >= 0)
            location->setCopiesInStock(num);
        else
            cout << "Stock cannot be negative." << endl;
    }
    else
    {
        cout << "Video not found." << endl;
    }
}

void videoListType::videoPrintTitle()
{
    for (const auto& video : videoList)
    {
        video.printTitle();
    }
}

void videoListType::print()
{
    for (const auto& video : videoList)
    {
        cout << video;
    }
}

void videoListType::insert(const videoType& newVideo)
{
    auto location = searchVideoList(newVideo.getTitle());

    if (location == videoList.end())
    {
        videoList.push_back(newVideo);
    }
    else
    {
        cout << "Video already exists." << endl;
    }
}

void videoListType::videoCheckInStock()
{
    cout << "\nVideos Currently in Stock" << endl;
    cout << "-------------------------" << endl;

    for (const auto& video : videoList)
    {
        if (video.getNoOfCopiesInStock() > 0)
        {
            cout << video.getTitle()
                << " - Copies available: "
                << video.getNoOfCopiesInStock() << endl;
        }
    }
}
