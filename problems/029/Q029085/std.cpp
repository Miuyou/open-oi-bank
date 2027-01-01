#include <bits/stdc++.h>
using namespace std;
using Num = vector<int>;

void trim(Num &a)
{
    while (a.size() > 1 && a.back() == 0)
        a.pop_back();
}

void sub(Num &a, const Num &b)
{
    int borrow = 0;
    for (int i = 0; i < (int)a.size(); ++i)
    {
        a[i] -= borrow;
        if (i < (int)b.size())
            a[i] -= b[i];
        borrow = a[i] < 0;
        if (borrow)
            a[i] += 10;
    }
    trim(a);
}

void put(Num &a, const Num &b, int pos)
{
    for (int i = 0; i < (int)b.size(); ++i)
        a[pos + i] += b[i];
}

void print(const Num &a)
{
    for (int i = (int)a.size() - 1; i >= 0; --i)
        cout << a[i];
    cout << "\n";
}

Num solve()
{
    int k;
    cin >> k;
    if (k == 0)
    {
        int p;
        cin >> p;
        Num a;
        do
        {
            a.push_back(p % 10);
            p /= 10;
        } while (p);
        return a;
    }
    Num low = solve();
    Num high = solve();
    Num mid = solve();
    sub(mid, low);
    sub(mid, high);
    print(mid);

    Num a(4 * k + 3);
    put(a, low, 0);
    put(a, mid, k);
    put(a, high, 2 * k);
    for (int i = 0; i < 4 * k + 2; ++i)
    {
        a[i + 1] += a[i] / 10;
        a[i] %= 10;
    }
    trim(a);
    return a;
}

int main()
{
    Num ans = solve();
    print(ans);
}
