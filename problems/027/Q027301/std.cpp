#include <bits/stdc++.h>
using namespace std;

struct A
{
    long long x;
    virtual long long f() const { return x; }
    long long g() const { return f() + 2 * x; }
};

struct B : A
{
    long long y;
    long long f() const override { return 4 * x + 3 * y; }
    long long g() const { return y; }
};

long long read(const A &a) { return a.g(); }
long long copy(A a) { return a.g(); }

int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        B b;
        cin >> b.x >> b.y;
        cout << read(b) << " " << copy(b) + b.g() << " " << b.A::g() + b.A::f() << "\n";
    }
    return 0;
}
