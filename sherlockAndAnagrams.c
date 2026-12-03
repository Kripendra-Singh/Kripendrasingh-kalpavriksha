int sherlockAndAnagrams(char* s)
{
    int n = strlen(s);
    int count = 0;

    
    int freq[5050][26];
    int total = 0;

    for (int i = 0; i < n; i++)
    {
        int curr[26] = {0};

        for (int j = i; j < n; j++)
        {
            curr[s[j] - 'a']++;

            
            for (int k = 0; k < total; k++)
            {
                int same = 1;

                for (int c = 0; c < 26; c++)
                {
                    if (freq[k][c] != curr[c])
                    {
                        same = 0;
                        break;
                    }
                }

                if (same)
                    count++;
            }

            
            for (int c = 0; c < 26; c++)
            {
                freq[total][c] = curr[c];
            }

            total++;
        }
    }

    return count;
}