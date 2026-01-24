#pragma once

#include "DrawableItem.hpp"
#include "DrawableElement.hpp"
#include "StrokeItem.hpp"
#include "RectangleItem.hpp"
#include "LineItem.hpp"
#include "ImageItem.hpp"
//#include "TextItem.hpp"
//#include "LineItem.hpp"


class DrawableFactory {
public:
    static DrawableItem* create(const DrawableElement& element) {
        return std::visit([](auto&& data) -> DrawableItem* {

            using ElementDataType = std::decay_t<decltype(data)>;

            if constexpr (std::is_same_v<ElementDataType, StrokeData>) {
                return new StrokeItem(data);
            }
            else if constexpr (std::is_same_v<ElementDataType, RectangleData>) {
                return new RectangleItem(data);
            }
            else if constexpr (std::is_same_v<ElementDataType, LineData>) {
                return new LineItem(data);
            }

            else if constexpr (std::is_same_v<ElementDataType, ImageData>) {
                return new ImageItem(data);
            }
            else if constexpr (std::is_same_v<ElementDataType, LineData>) {
                //return new LineItem(data);
                return nullptr; // dok se ne namesti
            }

            else {
                static_assert(always_false<ElementDataType>, "Nonexisting DrawableData type");
                return nullptr;
            }
        }, element.data);
    }

private:
    template <typename>
    static constexpr bool always_false = false;
};
