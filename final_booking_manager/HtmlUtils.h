#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include "Resource.h"

class HtmlUtils {
public:
    static std::string loadTemplate(const std::string& path) {
        std::ifstream file(path);
        if (!file)
        {
            return "";
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    static void replace(std::string& page, const std::string& placeholder, const std::string& value) {
        size_t pos = page.find(placeholder);
        while (pos != std::string::npos)
        {
            page.replace(pos, placeholder.length(), value);
            pos = page.find(placeholder, pos + value.length());
        }
    }

    static std::string renderResourceCard(const Resource& res) {
        std::string statusText = "Вільно";
        std::string statusClass = "status-free";
        std::string cardClass = "res-card";

        if (res.occupied)
        {
            statusText = "Зайнято";
            statusClass = "status-occupied";
            cardClass = "res-card card-dimmed";
        }

        std::string html =
            "<div class='" + cardClass + "'>"
            "  <div class='res-img' style='background-image: url(" + res.icon + "); "
            "  background-size: cover; background-position: center; height: 180px;'></div>"
            "  <div class='res-info'>"
            "    <div style='display:flex; justify-content:space-between; align-items:center; margin-bottom:10px;'>"
            "       <span class='type'>" + res.type + "</span>"
            "       <span class='status-badge " + statusClass + "'>" + statusText + "</span>"
            "    </div>"
            "    <h3>" + res.name + "</h3>"
            "    <p style='color: #666; font-size: 14px; min-height: 40px;'>" + res.description + "</p>"
            "    <div class='res-footer'>"
            "      <span class='price'>" + std::to_string((int)res.price) + " грн/год</span>";

        if (!res.occupied) {
            html += "<form action='/book' method='POST' style='margin:0;'>"
                "  <input type='hidden' name='res_id' value='" + std::to_string(res.id) + "'>"
                "  <button type='submit' class='nav-link' style='border:none; cursor:pointer; background:var(--primary); color:white;'>Бронювати</button>"
                "</form>";
        }
        else {
            html += "<button class='nav-link' disabled style='background:#ccc; border:none; color:white;'>Зайнято</button>";
        }

        html += "</div>"
            "  </div>"   
            "</div>";
        return html;
    }

    static std::string renderBookingCard(int bId, std::string name, std::string type, double price, std::string icon) {
        return
            "<div class='res-card'>"
            "  <div class='res-img' style='background-image: url(" + icon + "); "
            "  background-size: cover; background-position: center; height: 150px;'></div>"
            "  <div class='res-info'>"
            "    <span class='type'>" + type + "</span>"
            "    <h3>" + name + "</h3>"
            "    <div class='res-footer'>"
            "      <span class='price'>" + std::to_string((int)price) + " грн</span>"
            "      <form action='/cancel-booking' method='POST' style='margin:0;'>"
            "        <input type='hidden' name='booking_id' value='" + std::to_string(bId) + "'>"
            "        <button type='submit' class='nav-link' style='background:#ff4757; color:white; border:none; cursor:pointer;'>Скасувати</button>"
            "      </form>"
            "    </div>"
            "  </div>"
            "</div>";
    }

    static std::string alert(std::string title, std::string text, std::string icon, std::string url) {
        return "<html><script src='https://cdn.jsdelivr.net/npm/sweetalert2@11'></script><body style='background:#1a1a1a;'><script>"
            "Swal.fire({title:'" + title + "', text:'" + text + "', icon:'" + icon + "', confirmButtonColor:'#4834d4'}).then(()=>location='" + url + "');"
            "</script></body></html>";
    }
};