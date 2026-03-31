#define WIN32_LEAN_AND_MEAN
#include <iostream>
#include "Database.h"
#include "UserRepository.h"
#include "AuthService.h"
#include "httplib.h"
#include "Resource.h"
#include "HtmlUtils.h"
#include "BookingService.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    try {
        Database db("booking_manager.db");
        BookingService bookingService(db);
        UserRepository repo(db);
        AuthService auth(repo);
        httplib::Server svr;

        svr.set_mount_point("/", "./web");

        svr.Post("/login", [&](const httplib::Request& req, httplib::Response& res) {
            if (auth.loginUser(req.get_param_value("username"), req.get_param_value("password")))
            {
                res.set_redirect("/dashboard");
            }
            else {
                res.set_content(HtmlUtils::alert("Помилка", "Невірний логін!", "error", "/"), "text/html; charset=utf-8");
            }
            });

        svr.Get("/dashboard", [&](const httplib::Request& req, httplib::Response& res) {
            std::string cards_html = "";

            auto resources = bookingService.getAllResources();
            for (const auto& r : resources) {
                cards_html += HtmlUtils::renderResourceCard(r);
            }

            std::string page = HtmlUtils::loadTemplate("./web/dashboard.html");
            HtmlUtils::replace(page, "{{RESOURCE_LIST}}", cards_html);
            HtmlUtils::replace(page, "{{TOTAL_RES}}", std::to_string(bookingService.getCount("resources")));
            HtmlUtils::replace(page, "{{MY_BOOKINGS}}", std::to_string(bookingService.getCount("bookings", "user_id = 1")));

            res.set_content(page, "text/html; charset=utf-8");
            });

        svr.Post("/book", [&](const httplib::Request& req, httplib::Response& res) {
            int res_id = std::stoi(req.get_param_value("res_id"));
            if (bookingService.getCount("bookings", "resource_id = " + std::to_string(res_id)) > 0) {
                res.set_content(HtmlUtils::alert("Помилка", "Вже зайнято!", "warning", "/dashboard"), "text/html; charset=utf-8");
            }
            else {
                bookingService.addBooking(res_id);
                res.set_content(HtmlUtils::alert("Успіх", "Заброньовано!", "success", "/dashboard"), "text/html; charset=utf-8");
            }
            });

        svr.Post("/register", [&](const httplib::Request& req, httplib::Response& res) {
            std::string user = req.get_param_value("username");
            std::string pass = req.get_param_value("password");
            std::string confirm = req.get_param_value("confirm_password");

            if (user.empty() || pass.empty()) {
                res.set_content(HtmlUtils::alert("Помилка", "Заповніть усі поля!", "warning", "/"), "text/html; charset=utf-8");
            }
            else if (pass != confirm) {
                res.set_content(HtmlUtils::alert("Помилка", "Паролі не збігаються!", "error", "/"), "text/html; charset=utf-8");
            }
            else {
                // Викликаємо метод репозиторію для створення користувача
                if (repo.registerUser(user, pass)) {
                    res.set_content(HtmlUtils::alert("Успіх", "Аккаунт створено! Увійдіть.", "success", "/"), "text/html; charset=utf-8");
                }
                else {
                    res.set_content(HtmlUtils::alert("Помилка", "Користувач вже існує!", "error", "/"), "text/html; charset=utf-8");
                }
            }
            });

        svr.Get("/my-bookings", [&](const httplib::Request& req, httplib::Response& res) {
            std::string bookings_html = "";

            std::string sql = "SELECT b.id, r.name, r.type, r.price, r.icon FROM bookings b " "JOIN resources r ON b.resource_id = r.id WHERE b.user_id = 1;";

            db.query(sql, [](void* data, int argc, char** argv, char** colName) -> int {
                *(std::string*)data += HtmlUtils::renderBookingCard(
                    std::stoi(argv[0]), argv[1], argv[2], std::stod(argv[3]), argv[4]
                );
                return 0;
                }, &bookings_html);

            if (bookings_html.empty())
            {
                bookings_html = "<p style='color: white; text-align: center; grid-column: 1/-1;'>У вас поки немає активних бронювань.</p>";
            }

            std::string page = HtmlUtils::loadTemplate("./web/dashboard.html");

            size_t title_pos = page.find("Доступні ресурси");
            if (title_pos != std::string::npos)
            {
                page.replace(title_pos, 31, "Мої бронювання");
            }

            HtmlUtils::replace(page, "{{RESOURCE_LIST}}", bookings_html);
            HtmlUtils::replace(page, "{{TOTAL_RES}}", std::to_string(bookingService.getCount("resources")));
            HtmlUtils::replace(page, "{{MY_BOOKINGS}}", std::to_string(bookingService.getCount("bookings", "user_id = 1")));

            res.set_content(page, "text/html; charset=utf-8");
            });

        svr.Post("/cancel-booking", [&](const httplib::Request& req, httplib::Response& res) {
            bookingService.cancelBooking(std::stoi(req.get_param_value("booking_id")));
            res.set_content(HtmlUtils::alert("Скасовано", "Бронювання видалено", "info", "/my-bookings"), "text/html; charset=utf-8");
            });

        std::cout << "Server started: http://localhost:8080" << std::endl;
        svr.listen("0.0.0.0", 8080);
    }
    catch (const std::exception& e) { std::cerr << "Error: " << e.what() << std::endl; }
    return 0;
}