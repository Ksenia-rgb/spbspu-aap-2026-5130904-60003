#include <iostream>

int main()
{
    const int end_of_sequence = 0;
    const int wrong_type_of_ent = 1;
    const int not_enough_data = 2;

    int pre_prev_ent = 0;
    int prev_ent = 0;
    int ent = 0;
    int ent_count = 0;
    int loc_max_count = 0;
    int grt_lss_count = 0;

    while (true)
    {
        std::cin >> ent;
        if (std::cin.fail())
        {
            std::cerr << "ERROR. INVALID INPUT (Return code: 1)\n";
            return wrong_type_of_ent;
        }
        if (ent == end_of_sequence)
        {
            break;
        }
        if (ent_count >= 2)
        {
            if (prev_ent > pre_prev_ent && prev_ent > ent)
            {
                loc_max_count++;
            }
            if (prev_ent < pre_prev_ent && prev_ent > ent)
            {
                grt_lss_count++;
            }
        }
        pre_prev_ent = prev_ent;
        prev_ent = ent;
        ent_count++;
    }

    int return_code = 0;
    if (ent_count == 0)
    {
        std::cerr << "ERROR. NOT ENOUGH DATA FOR LOC-MAX (Return code: 2)\n";
        return_code = not_enough_data;
    }
    else
    {
        std::cout << loc_max_count << "\n";
    }
    std::cout << grt_lss_count << "\n";
    return return_code;
}

