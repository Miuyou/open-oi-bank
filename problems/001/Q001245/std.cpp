#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int n = s.size(), i = 0;
    vector<int> ans;
    while (true)
    {
        int cnt = 0;
        if (i < n && s[i] == '"')
        {
            ++i;
            while (i < n)
            {
                if (s[i] == '"')
                {
                    ++i;
                    if (i == n || s[i] != '"')
                        break;
                }
                ++cnt;
                ++i;
            }
        }
        else
        {
            while (i < n && s[i] != ',')
            {
                ++cnt;
                ++i;
            }
        }
        ans.push_back(cnt);
        if (i == n)
            break;
        ++i;
    }
    cout << ans.size() << "\n";
    for (int j = 0; j < (int)ans.size(); ++j)
    {
        if (j)
            cout << " ";
        cout << ans[j];
    }
}
