#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int price[N];
int main()
{
    int q;
    cin >> q;
    multiset<int> a;
    for (int i = 1; i <= q; ++i)
    {
        char c;
        int x;
        cin >> c >> x;
        if (c == 'A')
            a.insert(x);
        else if (c == 'R')
        {
            if (price[x])
            {
                a.insert(price[x]);
                price[x] = 0;
            }
        }
        else
        {
            auto it = a.upper_bound(x);
            if (it != a.begin())
            {
                --it;
                price[i] = *it;
                a.erase(it);
            }
            printf("%d\n", price[i]);
        }
    }
}
