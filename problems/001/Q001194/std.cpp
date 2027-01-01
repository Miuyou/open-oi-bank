#include <bits/stdc++.h>
using namespace std;
struct Card
{
    string id, name;
    int shelf, layer;
};

int main()
{
    int n;
    string key;
    cin >> n >> key;
    for (int i = 1; i <= n; ++i)
    {
        Card a;
        cin >> a.id >> a.name >> a.shelf >> a.layer;
        if (a.id == key)
        {
            cout << a.name << ' ' << a.shelf << ' ' << a.layer;
            return 0;
        }
    }
    cout << "NONE";
}
