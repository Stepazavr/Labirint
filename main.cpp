#include "labirint.h"
#include "print.h"
#include "gameData.h"


void testLabirint(Labirint& labirint) {
    using namespace consolePrint;

    print(labirint);

    printPath(labirint,labirint.findPath(Point(1, 1), Point(3, 3)));

    // labirint.deleteDoor(Point(2, 2));

    // labirint.print();

    printPath(labirint, labirint.findPath(Point(1, 1), Point(3, 3), false));
    printPath(labirint, labirint.findPath(Point(1, 1), Point(3, 3), true));

    //labirint.reset();

    //print(labirint);

    //printPath(labirint,labirint.findPath(Point(1, 1), Point(3, 3)));

}


int main(){

    std::vector<LabirintData> samples = makeLabirintSamples();

    Labirint labirint(samples[0]);

    testLabirint(labirint);
}
