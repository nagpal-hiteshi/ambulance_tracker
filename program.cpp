#include "splashkit.h"
#include <vector>

struct hdata
{
    string name;
    double x;
    double y;
    double distance;
};

struct rdata
{
    int total_cases;
    int lives_saved;
    int lives_lost;
};

double distance(double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

int read_number(string prompt)
{
    string text = "";
    write(prompt);
    text = read_line();

    while (!is_integer(text))
    {
        write_line("Please type a valid number.");
        write(prompt);
        text = read_line();
    }
    return convert_to_integer(text);
}

string read_text(string prompt)
{
    string text = "";
    write(prompt);
    text = read_line();

    while (text == "")
    {
        write_line("This cannot be empty.");
        write(prompt);
        text = read_line();
    }
    return text;
}

int read_severity()
{
    write_line("How serious is the case?");
    write_line("Enter 1 if the case is minor \nEnter 2 if it is serious \nEnter 3 if it is critical");

    int choice = read_number("Enter 1, 2 or 3: ");

    while (choice < 1 || choice > 3)
    {
        write_line("Please choose only 1, 2 or 3.");
        choice = read_number("Enter 1, 2 or 3: ");
    }
    return choice;
}

color severity_color(int severity)
{
    if (severity == 1) return color_green();
    if (severity == 2) return color_orange();
    return color_red();
}

string severity_name(int severity)
{
    if (severity == 1) return "Minor";
    if (severity == 2) return "Serious";
    return "Critical";
}

void sort_by_distance(hdata hospitals[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1 - i; j++)
        {
            if (hospitals[j].distance > hospitals[j + 1].distance)
            {
                hdata temp = hospitals[j];
                hospitals[j] = hospitals[j + 1];
                hospitals[j + 1] = temp;
            }
        }
    }
}

int choose_hospital(int severity)
{
    if (severity == 3) return 0;
    if (severity == 2) return 1;
    return 3;
}

int main()
{
    rdata records;
    records.total_cases = 0;
    records.lives_saved = 0;
    records.lives_lost = 0;

    double base_x = 400;
    double base_y = 330;

    write_line("EMERGENCY AMBULANCE SERVICE");
    write_line("");

    int number = read_number("Type 112 to call an ambulance (or 0 to quit): ");

    while (number != 0)
    {
        if (number != 112)
        {
            write_line("Wrong number! Emergency number is 112.");
        }
        else
        {
            // Patient details
            string name = read_text("Patient name: ");

            int age = read_number("Patient age: ");

            while (age < 0 || age > 120)
            {
                write_line("Please enter a realistic age.");
                age = read_number("Patient age: ");
            }
            int severity = read_severity();
            vector<hdata> hospitals(4);

            hospitals[0].name = "City Hospital";
            hospitals[0].x = 120;
            hospitals[0].y = 150;

            hospitals[1].name = "Care Hospital";
            hospitals[1].x = 680;
            hospitals[1].y = 150;

            hospitals[2].name = "Life Hospital";
            hospitals[2].x = 300;
            hospitals[2].y = 260;

            hospitals[3].name = "Metro Hospital";
            hospitals[3].x = 700;
            hospitals[3].y = 420;

            for (int i = 0; i < 4; i++)
            {
                hospitals[i].distance = distance(base_x, base_y, hospitals[i].x, hospitals[i].y);
            }

            sort_by_distance(hospitals.data(), 4);

            int target = choose_hospital(severity);
            color amb_color = severity_color(severity);

            write_line("");
            write_line("Ambulance assigned! Case: " + severity_name(severity));
            write_line("Going to: " + hospitals[target].name);
            write_line("(Look at the map window)");
            window w = open_window("Ambulance Map", 800, 500);

            double amb_x = base_x;
            double amb_y = base_y;

            double total = hospitals[target].distance;
            double speed = 2.0;

            double step_x = (hospitals[target].x - base_x) / total * speed;
            double step_y = (hospitals[target].y - base_y) / total * speed;

            string message = name + " (age " + std::to_string(age) + ") - " + severity_name(severity) + " case - heading to " + hospitals[target].name;

            bool arrived = false;   
            while (arrived == false)
            {
                process_events();
                if (arrived == false)
                {
                    if (distance(amb_x, amb_y, hospitals[target].x, hospitals[target].y) > speed)
                    {
                        amb_x = amb_x + step_x;
                        amb_y = amb_y + step_y;
                    }
                    else
                    {
                        amb_x = hospitals[target].x;
                        amb_y = hospitals[target].y;
                        arrived = true;
                        message = "Arrived at " + hospitals[target].name;
                    }
                }
                clear_screen(color_white());

                draw_text("AMBULANCE DISPATCH MAP", color_black(), 20, 15);
                draw_text(message, color_dark_blue(), 20, 40);
                fill_rectangle(color_gray(), base_x - 15, base_y - 15, 30, 30);
                draw_text("BASE", color_black(), base_x - 15, base_y + 20);

                draw_line(color_light_gray(), base_x, base_y, hospitals[target].x, hospitals[target].y);
                for (int i = 0; i < 4; i++)
                {
                    color h_color = color_blue();
                    if (i == target)
                    {
                        h_color = color_purple();
                    }

                    fill_rectangle(h_color, hospitals[i].x - 20, hospitals[i].y - 20, 40, 40);
                    draw_text("H", color_white(), hospitals[i].x - 4, hospitals[i].y - 6);
                    draw_text(hospitals[i].name, color_black(), hospitals[i].x - 30, hospitals[i].y + 25);
                    
                }
                fill_circle(amb_color, amb_x, amb_y, 12);
                draw_circle(color_black(), amb_x, amb_y, 12);

                refresh_screen(60);
            }
            delay(1500);
            close_window(w);

            write_line("");
            write_line("Ambulance reached " + hospitals[target].name + "!");

            write_line("What is the condition of the patient now?");
            write_line("Enter 1 if safe \nEnter 2 if not safe");

            int result = read_number("Enter 1 or 2: ");

            while (result != 1 && result != 2)
            {
                write_line("Please choose only 1 or 2.");
                result = read_number("Enter 1 or 2: ");
            }

            records.total_cases++;

            if (result == 1)
            {
                records.lives_saved++;
                write_line("Great! " + name + " is safe.");
            }
            else
            {
                records.lives_lost++;
                write_line("We are sorry. We did everything we could.");
            }
            write_line("");
            write_line("RECORDS");
            write_line("Total cases : " + std::to_string(records.total_cases));
            write_line("Lives saved : " + std::to_string(records.lives_saved));
            write_line("Lives lost  : " + std::to_string(records.lives_lost));
            write_line();
        }
        write_line("");
        number = read_number("Type 112 to call an ambulance (or 0 to quit): ");
    }

    write_line("");
    write_line("Final records -> Cases: " + std::to_string(records.total_cases) +", Saved: " + std::to_string(records.lives_saved) +", Lost: " + std::to_string(records.lives_lost));
    write_line("Stay safe. Goodbye!");

    return 0;
}