#include "Renderer.h"
#include <TFT_eSPI.h>
#include <LittleFS.h>
#include <vector>

void Renderer::draw_layer(TFT_eSprite &sprite, const char *path, uint8_t id, int x, int y, SpriteHeader &header) {
    auto file = LittleFS.open(path, "r");

    if (!file) return;
    if (header.height == 0) {
        auto* bytes = reinterpret_cast<uint8_t*>(&header);

        if (file.read(bytes, sizeof(header)) != sizeof(header)) return;
    }

    x -= header.width / 2;
    y -= header.height / 2;

    //каждые n/2 байтов - линия маски, где 1 - закрашены (автоматически черным), 0 - не закрашен
    //следующие n/2 байтов - линия белого цвета, где 1 - перекрашены в белый, 0 - не закрашен

    size_t row_bytes = (header.width + 7) / 8; //вычисляем длину одной строки изображения в байтах
    size_t mask_size = row_bytes * header.height; //вычисляем размер маски
    size_t buffer_size = mask_size * 2; //вычисляем полный размер спрайта

    static std::vector<uint8_t> buffer;
    buffer.resize(buffer_size);
    //проверяем существование файла и переносим файл на позицию нашего спрайта (id * n + 4 байта метаданных)
    if (!file.seek(id * buffer_size + sizeof(header))) return;
    //проверка на количество оставшихся байтов для чтения
    if (file.read(buffer.data(), buffer.size()) != buffer.size()) return;

    file.close();

    sprite.drawBitmap(x, y, buffer.data(), header.width, header.height, TFT_BLACK);//читаем байты маски
    sprite.drawBitmap(x, y, buffer.data() + mask_size, header.width, header.height, TFT_WHITE);//читаем байты белого цвета
}

void Renderer::print_sprite(Cat &cat, TFT_eSprite &sprite) {
    static SpriteHeader cat_header{};

    //сначала тело
    auto id_body = static_cast<uint8_t>(cat.body);
    draw_layer(sprite, "/sprites/body.bin" ,id_body, cat.x, cat.y, cat_header);
    //затем хвост
    auto id_tail = static_cast<uint8_t>(cat.tail);
    draw_layer(sprite, "/sprites/tail.bin" ,id_tail, cat.x, cat.y, cat_header);
    //затем голову
    auto id_head = static_cast<uint8_t>(cat.head);
    draw_layer(sprite, "/sprites/head.bin" ,id_head, cat.x, cat.y, cat_header);
    //затем глаза
    auto id_eyes = static_cast<uint8_t>(cat.eyes);
    draw_layer(sprite, "/sprites/eyes.bin" ,id_eyes, cat.x, cat.y, cat_header);

}
