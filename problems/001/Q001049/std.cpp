#include <bits/stdc++.h>
using namespace std;
map<string, int> id;
bool ok[100005];
int main()
{
    int n, m;
    cin >> n >> m;
    string s;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        id[s + "/" + s + ".cpp"] = i;
    }
    while (m--)
    {
        cin >> s;
        if (id.count(s))
            ok[id[s]] = true;
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (!ok[i])
            ++cnt;
    cout << cnt;
    for (int i = 1; i <= n; ++i)
        if (!ok[i])
            cout << ' ' << i;
}
