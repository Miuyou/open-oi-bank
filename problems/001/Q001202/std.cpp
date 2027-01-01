#include <bits/stdc++.h>
using namespace std;
struct Card
{
    int id, t, p;
};
bool better(Card a, Card b)
{
    if (!b.id)
        return true;
    if (a.t != b.t)
        return a.t < b.t;
    if (a.p != b.p)
        return a.p < b.p;
    return a.id < b.id;
}
int main()
{
    int n, q;
    cin >> n >> q;
    Card first{}, second{};
    for (int i = 1; i <= n; ++i)
    {
        Card a;
        a.id = i;
        cin >> a.t >> a.p;
        if (better(a, first))
        {
            second = first;
            first = a;
        }
        else if (better(a, second))
            second = a;
    }
    while (q--)
    {
        Card a;
        cin >> a.id >> a.t >> a.p;
        Card b = a.id == first.id ? second : first;
        cout << (better(a, b) ? a.id : b.id) << '\n';
    }
}
