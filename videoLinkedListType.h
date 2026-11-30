
#ifndef H_VideoLinkedListType
#define H_VideoLinkedListType

#include <iostream>
#include <string>
#include <list>
#include "videoType.h"

using namespace std;

class videoListType
{
public:
    bool videoSearch(string title);

    bool isVideoAvailable(string title);

    void videoCheckIn(string title);

    void videoCheckOut(string title);

    bool videoCheckTitle(string title);

    void videoUpdateInStock(string title, int num);

    void videoSetCopiesInStock(string title, int num);

    void videoPrintTitle();

    void print();

    void insert(const videoType&);

    // Displays all videos that currently have copies in stock.
    void videoCheckInStock();

private:
    list<videoType> videoList;

    list<videoType>::iterator searchVideoList(string title);
};

#endif
