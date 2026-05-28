#pragma once

#include "context.h"
#include "qcolor.h"
#include "utility/assets.h"
#include "utility/painter.h"
#include <algorithm>
#include <vector>
#include <memory>
#include <QDebug>

class InventoryKey;

class InventoryObject {
public:
    virtual ~InventoryObject() = default;
    virtual const InventoryKey* AsKey() const { return nullptr; }
    virtual bool IsWater() const { return false; }
    virtual void Draw(DrawContext& context, int offset) const = 0;
};

class InventoryKey : public InventoryObject {
public:
    InventoryKey(const GameContext& context, const std::string& name, QColor color)
        : key_name_(name) {
        asset_ = context.asset_loader.LoadSprite("inventory", "inventory-key");
        if (asset_.pixmap.isNull()) qWarning() << "Failed to load inventory-key sprite";
        asset_.ChangeColor(color);
    }

    const std::string GetName() const { return key_name_; }
    const InventoryKey* AsKey() const override { return this; }
    void Draw(DrawContext& context, int offset) const override {
        context.painter.DrawInventoryItem(offset, asset_);
    }
    const Asset& GetAsset() const { return asset_; }
private:
    std::string key_name_;
    Asset asset_;
};

class InventoryWater : public InventoryObject {
public:
    InventoryWater(const GameContext& context) {
        asset_ = context.asset_loader.LoadSprite("inventory", "drop");
    }
    bool IsWater() const override { return true; }
    void Draw(DrawContext& context, int offset) const override {
        context.painter.DrawInventoryItem(offset, asset_);
    }
private:
    Asset asset_;
};

class Inventory {
public:
    bool Store(const std::shared_ptr<InventoryObject>& object) {
        if (!object) return false;

        if (auto key = object->AsKey()) {
            if (FindItem([&](const auto& item) {
                    auto ek = item->AsKey();
                    return ek && ek->GetName() == key->GetName();
                })) {
                return false;
            }
        }

        inventory_.push_back(object);
        return true;
    }

    bool Remove(const InventoryObject* item) {
        auto it = std::find_if(inventory_.begin(), inventory_.end(),
                               [item](const auto& i) { return i.get() == item; });
        if (it != inventory_.end()) {
            inventory_.erase(it);
            return true;
        }
        return false;
    }

    template<class Comp>
    InventoryObject* FindItem(Comp compare) const {
        auto it = std::find_if(inventory_.begin(), inventory_.end(), compare);
        return it != inventory_.end() ? it->get() : nullptr;
    }

    const auto& GetItems() const { return inventory_; }

private:
    std::vector<std::shared_ptr<InventoryObject>> inventory_;
};
