#include <bits/stdc++.h>
using namespace std;
struct Pair
{
    long long wood, cloth;
};
union Data
{
    long long iron;
    Pair other;
};
struct Sheet
{
    char type;
    Data val;
} s[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        char t;
        int i;
        long long x, y;
        cin >> t >> i >> x;
        if (t == 'I')
        {
            if (s[i].type == t)
                s[i].val.iron += x;
            else
                s[i].val.iron = x;
        }
        else
        {
            cin >> y;
            if (s[i].type == t)
            {
                s[i].val.other.wood += x;
                s[i].val.other.cloth += y;
            }
            else
            {
                s[i].val.other.wood = x;
                s[i].val.other.cloth = y;
            }
        }
        s[i].type = t;
    }
    long long iron = 0, wood = 0, cloth = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i].type == 'I')
            iron += s[i].val.iron;
        if (s[i].type == 'W')
        {
            wood += s[i].val.other.wood;
            cloth += s[i].val.other.cloth;
        }
    }
    cout << iron << ' ' << wood << ' ' << cloth;
}
