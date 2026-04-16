#include "LinkedList.hpp"


int main(){
    LinkedList<int>* l = new LinkedList<int>(); // creation of a dynamic LinkedList of int
    l->pushBack(1);
    l->pushBack(2);
    l->pushBack(3);
    l->pushBack(4);
    l->pushBack(5);
    std::cout << "####### METHODS ########" << std::endl;
    std::cout << "" << std::endl;
    std::cout << "with push_back method we insert '1','2','3','4','5': ";
    l->printList();

    l->pushFront(4);
    std::cout << "with push_front method we insert '4' : ";
    l->printList();

    std::cout << "with push method we insert '19' at the third node : ";
    l->push(3, 19);
    l->printList();
    std::cout << "the length of the linkedList is : " << l->lengthList() << std::endl;

    l->popBack();
    std::cout << "the last element was delete : ";
    l->printList();
    std::cout << "the length of the linkedList is : " << l->lengthList() << std::endl;

    l->popFront();
    std::cout << "the first element was delete : ";
    l->printList();
    std::cout << "the length of the linkedList is : " << l->lengthList() << std::endl;

    l->remove(3);
    std::cout << "the third element of the linkedList was delete : ";
    l->printList();
    std::cout << "the length of the linkedList is : " << l->lengthList() << std::endl;
    
    std::cout << "" << std::endl;
    std::cout << "############### OPERATORS ################" << std::endl;
    std::cout << "" << std::endl;
    LinkedList<int> m1;
    LinkedList<int> m2;
    LinkedList<int> m3;
    m1 = m1 + 1;
    m1 = m1 + 2;
    m1 = m1 + 3;
    m1 = m1 + 4;
    m1 = m1 + 5;
    m2 = m1;
    std::cout << "we add elements to m1 with the operator + : ";
    m1.printList();
    std::cout << "we copy elements from m1 to m2 with the operator = : ";
    m2.printList();


    m1 - 1;
    m1 - 2;
    std::cout << "we remove elements with the operator - : ";
    m1.printList();
    std::cout << "m1 with operator << : " << m1 << std::endl;
    std::cout << "m2 with operator << : " << m2 << std::endl;

    std::cout << "" << std::endl;
    std::cout << "####### ITERATORS #######" << std::endl;
    std::cout << "" << std::endl;
    std::cout << "loop using begin() and end() : " << std::endl;
    for(auto it = m2.begin(); it != m2.end(); ++it){
        std::cout << *it << "-";
    }

    std::cout << "" << std::endl;

    std::cout << "loop with value : list : " << std::endl;
    for(auto value : m2){
        std::cout << value << "-";
    }
    std::cout << "" << std::endl;


    // delete l; // free the memory

    return 0;
}