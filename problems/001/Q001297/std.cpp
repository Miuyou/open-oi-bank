#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, p;
    cin >> s >> p;
    int ans = 0;
    while (1)
    {
        size_t i = s.find(p);
        if (i == string::npos)
            break;
        s.erase(i, p.size());
        ans++;
    }
    cout << ans << "\n";
    if (s.empty())
        cout << "EMPTY";
    else
        cout << s;
}
