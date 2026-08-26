#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
class Product {
public:
    string name, category, image;
    float mrp, discount;
    int stock;
    Product(string n,string c,string im,float m,float d,int s) {
        name=n; category=c; image=im;
        mrp=m; discount=d; stock=s;
    }
    float price() {
        return mrp-(mrp*discount/100);
    }
    void show() {
        cout<<"\n[ "<<image<<" ]";
        cout<<"\nProduct: "<<name;
        cout<<"\nBrand: Himalaya";
        cout<<"\nMRP: Rs."<<mrp;
        cout<<"\nDiscount: "<<discount<<"%";
        cout<<"\nOffer Price: Rs."<<price();
        cout<<"\nStock: "<<stock<<endl;
    }
};
string lower(string s) {
    transform(s.begin(),s.end(),s.begin(),::tolower);
    return s;
}
int main() {
    Product p[] = {
        {"Himalaya Neem Face Wash","Facewash","facewash.jpg",180,15,20},
        {"Himalaya Aloe Face Wash","Facewash","aloefacewash.jpg",220,20,15},
        {"Himalaya Moisturizer","Moisturizer","moisturizer.jpg",250,10,18},
        {"Himalaya Aloe Gel","AloeGel","aloegel.jpg",200,15,20},
        {"Himalaya Face Scrub","Scrub","scrub.jpg",180,20,15},
        {"Himalaya Lip Balm","Lipbalm","lipbalm.jpg",120,10,25},
        {"Himalaya Sunscreen","Sunscreen","sunscreen.jpg",350,20,15},
        {"Himalaya Face Cream","Facecream","facecream.jpg",280,15,18},
        {"Himalaya Kajal","Kajal","kajal.jpg",250,10,12},
        {"Himalaya Body Lotion","Bodylotion","bodylotion.jpg",300,20,15}
    };
    int n=10;
    char again='y';
    while(again=='y'||again=='Y') {
        int index[10],count=0,choice,qty;
        string search,name,address,pincode;
        cout<<"\n================================";
        cout<<"\n      HIMALAYA BEAUTY SHOP";
        cout<<"\n================================";
        cout<<"\n\nSearch Category: ";
        cin>>search;
        search=lower(search);
        for(int i=0;i<n;i++)
            if(lower(p[i].category)==search)
                index[count++]=i;
        if(count==0) {
            cout<<"\nCategory Not Found!";
            cout<<"\nTry: Facewash, Moisturizer, Sunscreen";
            continue;
        }
        cout<<"\n===== HIMALAYA PRODUCTS =====\n";
        for(int i=0;i<count;i++)
            cout<<"\n"<<i+1<<". "<<p[index[i]].name;
        cout<<"\n\nChoose Product: ";
        cin>>choice;
        if(choice<1||choice>count) {
            cout<<"\nInvalid choice!";
            continue;
        }
        Product &item=p[index[choice-1]];
        cout<<"\n===== PRODUCT DETAILS =====";
        item.show();
        cout<<"\nEnter Quantity: ";
        cin>>qty;
        if(qty<=0||qty>item.stock) {
            cout<<"\nQuantity not available!";
            continue;
        }
        float total=item.price()*qty;
        cout<<"\n===== SHOPPING CART =====";
        cout<<"\nProduct: "<<item.name;
        cout<<"\nQuantity: "<<qty;
        cout<<"\nOffer Price: Rs."<<item.price();
        cout<<"\nTotal Amount: Rs."<<total;
        cout<<"\n\n===== DELIVERY DETAILS =====";
        cout<<"\nEnter Name: ";
        cin.ignore();
        getline(cin,name);
        cout<<"Enter Address: ";
        getline(cin,address);
        cout<<"Enter Pincode: ";
        cin>>pincode;
        cout<<"\n===== ORDER CONFIRMED =====";
        cout<<"\nOrder ID: HM1025";
        cout<<"\nCustomer: "<<name;
        cout<<"\nDelivery Address: "<<address;
        cout<<"\nPincode: "<<pincode;
        cout<<"\nEstimated Delivery: 5 Days";
        cout<<"\n\n===== ORDER TRACKING =====";
        cout<<"\nOrder Confirmed";
        cout<<"\nProduct Shipped";
        cout<<"\nOut for Delivery";
        cout<<"\nDelivered";
        cout<<"\n\n===== ORDER RECEIVED =====";
        cout<<"\nOrder ID: HM1025";
        cout<<"\nProduct: "<<item.name;
        cout<<"\nStatus: DELIVERED";
        cout<<"\nYour Himalaya order has been received!";
        cout<<"\nThank you for shopping!";
        cout<<"\n\nSearch another category? (y/n): ";
        cin>>again;
    }
    cout<<"\n\nShopping session ended.";
    return 0;
}