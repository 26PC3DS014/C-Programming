typedef struct {
    int n;
    int discount;
    int count;
    int price[201];
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)malloc(sizeof(Cashier));

    obj->n = n;
    obj->discount = discount;
    obj->count = 0;

    for (int i = 0; i < productsSize; i++) {
        obj->price[products[i]] = prices[i];
    }

    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    obj->count++;

    double total = 0.0;

    for (int i = 0; i < productSize; i++) {
        total += obj->price[product[i]] * amount[i];
    }

    if (obj->count % obj->n == 0) {
        total = total * (100 - obj->discount) / 100.0;
    }

    return total;
}

void cashierFree(Cashier* obj) {
    free(obj);
}



input:n = 3
discount = 50
products = [1, 2, 3, 4, 5, 6, 7]
prices = [100, 200, 300, 400, 500, 600, 700]

Order 1:
product = [1, 2]
amount  = [1, 1]

Order 2:
product = [3, 4]
amount  = [1, 1]

Order 3:
product = [5, 6, 7]
amount  = [1, 1, 1]



output:300.00
700.00
900.00