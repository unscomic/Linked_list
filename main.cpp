#include<iostream>
#include<stdexcept>
using namespace std;
template<typename T>
class ListNode{
public:
    T val;
    ListNode * next;
    ListNode(){
        next=nullptr;
    }
    ListNode(T val,ListNode* next=nullptr){
        this->val=val;
        this->next=next;
    }
};
template<typename T>
class MyList{
private:
    int count;
    ListNode<T>* head;
    ListNode<T>* find(int pos)const{//用下标查找节点指针
        if(pos<0||pos>=count){
            throw runtime_error("错误：查找的下标位置没有元素,是空的");
        }
        ListNode<T>* p=head;
        for(int i=0;i<pos;i++){
            p=p->next;
        }
        return p;
    }
public:
    MyList(){
        count=0;
        head=nullptr;
    }
    MyList(const MyList& other){//拷贝构造函数
        count=other.count;
        head=nullptr;
        ListNode<T>* p=other.head;
        ListNode<T>* tail=nullptr;
        while(p!=nullptr){
            ListNode<T>* newnode=new ListNode<T>(p->val);
            if(head==nullptr){
                head=newnode;
                tail=newnode;
            }else{
                tail->next=newnode;
                tail=tail->next;
            }
            p=p->next;
        }
    }
    void swap(MyList& other){//交换函数
        std::swap(count,other.count);
        std::swap(head,other.head);
    }
    ~MyList(){//析构函数
        clear();
    }

    MyList<T>& operator=(const MyList& other){
        if(this==&other){
            return *this;
        }
        MyList temp(other);
        swap(temp);
        return *this;

    }

    //功能实现区

    void clear(){
        count=0;
        ListNode<T>* last=nullptr,*p=head;
        while(p!=nullptr){
            last=p;
            p=p->next;
            delete(last);
        }
        head=nullptr;
    }

    int size()const{
        return count;
    }

    T retrieve(int pos)const{
        if(pos<0||pos>=count){
            cout<<"越界访问！从下标访问元素失败"<<endl;
            exit(1);
        }
        ListNode<T> * p=find(pos);
        return p->val;
    }

    void replace(int pos,T tar){
        if(pos<0||pos>=count){
            cout<<"越界访问！取代元素失败"<<endl;
            return;
        }
        ListNode<T>* p=find(pos);
        p->val=tar;
    }

    void insert(int pos,T tar){
        if(pos<0||pos>count){
            cout<<"越界访问！插入元素失败"<<endl;
            return;
        }
        count++;
        ListNode<T>* newnode=new ListNode<T>(tar);
        if(pos==0){
            newnode->next=head;
            head=newnode;
            return;
        }
        ListNode<T>* frontnode=find(pos-1);
        newnode->next=frontnode->next;
        frontnode->next=newnode;

    }

    void remove(int pos){
        if(pos<0||pos>=count){
            cout<<"越界访问！移除元素失败"<<endl;
            return;
        }
        count--;
        if(pos==0){
            ListNode<T>* temp=head;
            head=head->next;
            delete(temp);
            return;
        }
        ListNode<T>* frontnode=find(pos-1);
        ListNode<T>* node=frontnode->next;
        frontnode->next=node->next;
        delete(node);
    }
    void traverse(void (*operation)(ListNode<T>* node)){
        ListNode<T>* p=head;
        while(p!=nullptr){
            (*operation)(p);
            p=p->next;
        }
    }
};
template<typename T>
void show(ListNode<T>* node){
    cout<<node->val<<" ";
}
int main(){
    MyList<int> arr;
    int number;
    while(cin>>number){//加元素
        if(number==-1){
            break;
        }
        arr.insert(arr.size(),number);
    }

    int x,y;
    while(cin>>x>>y){//插入元素
        if(x==-1&&y==-1){
            break;
        }
        arr.insert(x,y);
    }

    while(cin>>x){//移除元素
        if(x==-1){
            break;
        }
        arr.remove(x);

    }

    while(cin>>x>>y){//修改元素
        if(x==-1&y==-1){
            break;
        }
        arr.replace(x,y);
    }

    arr.traverse(show);
}
