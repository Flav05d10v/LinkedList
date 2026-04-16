#ifndef LISTE_HPP
#define LISTE_HPP

#include <cstdio>
#include <iostream>

template <class T> class LinkedList{
    private:
        class Node{
            private:
                Node* next;
                Node* previous;
                T value;

            public:
                Node(){  // default constructor
                    this->next = nullptr;
                    this->previous = nullptr;
                }
                Node(const Node& n){ // copy constructor
                    this->value = n.value;
                    this->next = nullptr; // we copy just the value of the node
                    this->previous = nullptr; // we copy just the value of the node
                     
                }
                Node(T& v){
                    this->next = nullptr;
                    this->previous = nullptr;
                    this->value = v;
                }
                Node(Node* n, Node* p){
                    this->next = n;
                    this->previous = p;
                }
                Node(Node* n, Node* p, T& v){
                    this->next = n;
                    this->previous = p;
                    this->value = v;
                }

                // guetters
                Node* get_next(){
                    return this->next;
                }
                Node* get_previous(){
                    return this->previous;
                }
                T& get_value(){
                    return this->value;
                }

                // setters
                void set_next(Node* n){
                    this->next = n;
                }
                void set_previous(Node* p){
                    this->previous = p;
                }
                void set_value(T val){
                    this->value = val;
                }
        };

        Node* head;
        Node* tail;

    public:
        LinkedList(){ // default constructor
            this->head = nullptr;
            this->tail = nullptr;
        }

        LinkedList(const LinkedList& l){ // copy constructor
            this->head = nullptr;
            this->tail = nullptr;
            for(Node* n = l.head; n != nullptr; n = n->get_next()){
                this->pushBack(n->get_value());
            }
        }

        LinkedList(Node* h){
            this->head = h;
            this->tail = nullptr;
        }

        LinkedList(Node* h, Node* t){
            this->head = h;
            this->tail = t;
        }

        /**
            @brief this function delete properly a linkedList
         */
        void clear(){
            Node* current = head;
            while(current != nullptr){
                Node* next = current->get_next();
                delete current;
                current = next;
            }
            head = nullptr;
            tail = nullptr;
        }

        ~LinkedList(){ // destructor
            clear();
        }

        //methods

         /**
            @brief this method print a linkedlist
         */
        void printList(){
            Node* n = head;
            std::cout << "list :     ";
            while(n != nullptr){
                std::cout << "[" << n->get_value() << "]" << "-";
                n = n->get_next();
            }
            std::cout << "" << std::endl;
        }

        /**
            @brief this method add an element at the end of the linkedlist.
            @param value this is a template of a value
         */
        void pushBack(T value){
            Node* newnode = new Node(nullptr, this->tail, value);
            if(!(this->tail == nullptr)){
                this->tail->set_next(newnode);
                this->tail = newnode;
            }else{
                this->head = newnode;
                this->tail = newnode;
            }
        }

        /**
            @brief this method add an element at the beginning of the linkedlist
            @param value this is a template of a value
         */
        void pushFront(T value){
            Node* newnode = new Node(this->head, nullptr, value);
            if(head == nullptr){
                this->pushBack(value);
                return;
            }
            if(!(this->head->get_previous() == nullptr)){
                newnode->set_previous(nullptr);
                this->head->set_next(newnode);
                this->head = newnode;
            }else{
                this->head = newnode;
                this->tail = newnode;
            }
        }

        /**
            @brief this method insert an object in the linkedlist at the position decided by the user.
            @param index an int
            @param value this is a template of a value
         */
        void push(int index, T value){
            Node* newnode = new Node(value);
            Node* current = head;
            int pos = 0;

            if(this->head == nullptr){ // if the linkedlist is empty.
                this->pushBack(value);
                return;
            }

            if(index <= 0){ // if the element is insert at the beginning of the linkedlist.
                this->pushFront(value);
                return;
            }

            while(current->get_next() != nullptr && pos < index - 1){
                current = current->get_next();
                pos = pos + 1;
            }

            Node* next = current->get_next();
            newnode->set_next(current->get_next()); //  the next node of the newnode is the next node of the current node / the newnode take the place of the current one
            current->set_next(newnode); // now the next node of the current node become the newnode
            newnode->set_previous(current);
            next->set_previous(newnode);

            if(current == tail){ // if the element is insert at the end of the linkedlist, the tail become the newnode else nothing change.
                tail = newnode;
            }    
        }

        /**
            @brief this method return the size of the linkedlist
            @return an int
            
         */
        int lengthList(){
            Node* n;
            if(this->head == nullptr){
                return 0;
            }else{
                int len = 1; // the length is 1 or more
                for(n = head; n->get_next() != nullptr; n = n->get_next()){
                    len = len + 1;
                }
                return len;
            }
        }

        /**
            @brief this method remove the last element of the linkedList
        */
        void popBack(){
            Node* n = head;
            if(n == nullptr){
                std::cout << "Nothing to pop yet." << std::endl;
                return;
            }
            while(n->get_next() != nullptr){
                n = n->get_next();
            }
            tail = n->get_previous();
            Node* p = n->get_previous();
            p->set_next(nullptr);
            delete n;
        }

        /**
            @brief this method remove the first element of the linkedList
         */
        void popFront(){
            Node* h = head;
            if(h == nullptr){
                std::cout << "Nothing to pop yet." << std::endl;
                return;
            }
            Node* n = h->get_next();
            n->set_previous(nullptr);
            head = n;
            delete h;
        }

        /**
            @brief this method remove an element at an index
            @param int an index
         */
        void remove(int index){
            index--;
            Node* current = head;
            int pos = 0;

            if(head == nullptr){ // if the linkedList is empty
                std::cout << "Nothing to remove." << std::endl;
                return;
            }
            if(index == 0){ // if the element is the first of the linkedList
                this->popFront();
                return;
            }
            while(current != nullptr && pos < index){ // go to the next node
                current = current->get_next();
                pos = pos + 1;
            }
            if(current == tail){ // if the element is the last of the linkedList
                this->popBack();
                return;
            }
            
            // anywhere in the linkedList except at the end or at the begin.
            Node* prev = current->get_previous();
            Node* next = current->get_next();

            prev->set_next(next);
            next->set_previous(prev);

            delete current;
        }


        //########## OVERLOADED OPERATORS ##########

        /**
            @brief this is a overloaded operator +
            @param data the variable to insert in the linkedList
            @return the actual linkedList

        */
        LinkedList<T> operator+(T data){
            this->pushBack(data);
            return *this;
        }

        /**
            @brief this is a overloaded operator =
            @param l a référence to a linkedList
            @return the actual linkedList

        */
        LinkedList<T>& operator=(const LinkedList<T>& l){
            if(this == &l){ // to allowed: m1 = m1 the pointer point to the same adress in this case
                return *this;
            }

            this->clear(); // clear the actual list

            for(Node* n = l.head; n != nullptr; n = n->get_next()){ // fill the list with the new values from the second list
                this->pushBack(n->get_value());
            }
            return *this;
        }

        /**
            @brief this is a overloaded operator -
            @param nb_node an int
            @return the actual linkedList

        */
        LinkedList<T> operator-(int nb_node){
            if(nb_node > this->lengthList()){ // if the linkedList not as long as the number of nodes to remove
                std::cout << "you can't remove as many nodes as that" << std::endl;
                return *this;
            }
            for(int i = 0; i < nb_node; i++){
                this->popBack();
            }
            return *this;
        }

        //############ OVERLOADED ITERATORS ###############
        class Iterator{
            private:
                Node* current;

            public:
                Iterator(Node* node) : current(node){} // constructor

                /**
                    @brief this is a overloaded iterator ++ (post-incrementation it++)
                */
                Iterator operator++(int){
                    Iterator temp = *this;
                    current = current->get_next();
                    return temp;
                }

                /**
                    @brief this is a overloaded iterator ++ (pré-incrementation ++it)
                */
                Iterator& operator++(){
                    current = current->get_next();
                    return *this;
                }

                /**
                    @brief this is a overloaded iterator !=
                    @param it a reference to an instance of Iterator
                 */
                bool operator!=(const Iterator& it){
                    return current != it.current;
                }

                /**
                    @brief this is a overloaded iterator ==
                    @param it a reference to an instance of Iterator
                 */
                bool operator==(const Iterator& it){
                    return current == it.current;
                }

                /**
                    @brief this is a overloaded iterator *
                 */
                T& operator*(){
                    return current->get_value();
                }
        };

        Iterator begin(){
            return Iterator(head);
        }

        Iterator end(){
            return Iterator(nullptr);
        }

        template <class U>
        friend std::ostream& operator<<(std::ostream& out, const LinkedList<U>& l); // declaration for the operator <<        
};

/**
    @brief this is a overloaded operator <<
    @param out the stream of the output
    @param l the reference to a LinkedList of template
    @return an output stream
*/
template <class T>
std::ostream& operator<<(std::ostream& out, const LinkedList<T>& l){
    typename LinkedList<T>::Node* n = l.head; // we put typename in front for the compiler because we are out of the class LinkedList and we are using template

    while(n != nullptr){
        out << "[" << n->get_value() << "]-";
        n = n->get_next();
    }

    return out;
}

#endif