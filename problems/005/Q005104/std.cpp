#include <bits/stdc++.h>
using namespace std;
map<string, int> id;
int main()
{
    int n, cnt = 0;
    cin >> n;
    while (n--)
    {
        string a;
        cin >> a;
        string b = a;
        reverse(b.begin(), b.end());
        a = min(a, b);
        if (!id.count(a))
            id[a] = ++cnt;
        cout << id[a] << " ";
    }
}
