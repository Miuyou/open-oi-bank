#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    vector<int> pos;
    for (int i = 1; 2 * i <= n; ++i)
    {
        if (i > 1 && s[0] == '0')
            continue;
        if (n - i > 1 && s[i] == '0')
            continue;
        if (2 * i < n || s.compare(0, i, s, i, i) < 0)
            pos.push_back(i);
    }
    cout << pos.size() << "\n";
    for (int i = 0; i < (int)pos.size(); ++i)
        printf("%d%c", pos[i], i + 1 == (int)pos.size() ? '\n' : ' ');
}
