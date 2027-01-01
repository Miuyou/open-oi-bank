#include <bits/stdc++.h>
using namespace std;
class Car
{
    long long p = 0, b;
    int dir = 0;
    bool step(int d, int l, int c)
    {
        int t = d > 0 ? 1 : -1;
        long long w = abs(d);
        if (dir && dir != t)
            w += c;
        if (p + d < 0 || p + d > l || w > b)
            return false;
        p += d;
        b -= w;
        dir = t;
        return true;
    }

public:
    Car(int x) : b(x) {}
    bool run(const vector<int> &a, int l, int c)
    {
        Car t = *this;
        for (int d : a)
            if (!t.step(d, l, c))
                return false;
        *this = t;
        return true;
    }
    void print() const
    {
        cout << p << " " << b << "\n";
    }
};
int main()
{
    int n, m, l, b, c;
    cin >> n >> m >> l >> b >> c;
    vector<Car> a(n + 1, Car(b));
    while (m--)
    {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'C')
            a[y] = a[x];
        else
        {
            vector<int> d(y);
            for (int &v : d)
                cin >> v;
            cout << a[x].run(d, l, c) << " ";
            a[x].print();
        }
    }
}
