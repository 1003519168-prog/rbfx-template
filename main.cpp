#include <Urho3D/Urho3DAll.h>

using namespace Urho3D;

class OmniumApp : public Application
{
    URHO3D_OBJECT(OmniumApp, Application);

public:
    explicit OmniumApp(Context* context) : Application(context) {}

    void Setup() override
    {
        engineParameters_[EP_WINDOW_TITLE] = "OMNIUM";
        engineParameters_[EP_WINDOW_WIDTH] = 1280;
        engineParameters_[EP_WINDOW_HEIGHT] = 720;
        engineParameters_[EP_WINDOW_RESIZABLE] = true;
        engineParameters_[EP_FULL_SCREEN] = false;
    }

    void Start() override
    {
        GetSubsystem<Input>()->SetMouseVisible(true);

        auto* cache = GetSubsystem<ResourceCache>();
        auto* root = GetSubsystem<UI>()->GetRoot();
        root->SetDefaultStyle(cache->GetResource<XMLFile>("UI/DefaultStyle.xml"));

        auto* window = root->CreateChild<Window>();
        window->SetSize(1280, 720);
        window->SetLayout(LM_VERTICAL, 8, IntRect(10, 10, 10, 10));
        window->SetStyleAuto();

        auto* toolbar = window->CreateChild<UIElement>();
        toolbar->SetLayout(LM_HORIZONTAL, 10);
        toolbar->SetFixedHeight(32);

        auto* clearBtn = toolbar->CreateChild<Button>();
        clearBtn->SetFixedSize(80, 28);
        clearBtn->SetStyleAuto();
        auto* clearLabel = clearBtn->CreateChild<Text>();
        clearLabel->SetText("Clear");
        clearLabel->SetAlignment(HA_CENTER, VA_CENTER);
        clearLabel->SetStyleAuto();
        SubscribeToEvent(clearBtn, E_RELEASED, URHO3D_HANDLER(OmniumApp, HandleClear));

        auto* dropdown = toolbar->CreateChild<DropDownList>();
        dropdown->SetFixedSize(140, 28);
        dropdown->SetStyleAuto();
        for (const char* mode : {"Plain Text", "Code Mode", "Notes"})
        {
            auto* item = dropdown->CreateChild<Text>();
            item->SetText(mode);
            item->SetStyleAuto();
            dropdown->AddItem(item);
        }

        wrapOn_ = CreateRadioOption(toolbar, "Wrap", true);
        wrapOff_ = CreateRadioOption(toolbar, "No Wrap", false);
        SubscribeToEvent(wrapOn_, E_TOGGLED, URHO3D_HANDLER(OmniumApp, HandleRadioToggle));
        SubscribeToEvent(wrapOff_, E_TOGGLED, URHO3D_HANDLER(OmniumApp, HandleRadioToggle));

        editor_ = window->CreateChild<LineEdit>();
        editor_->SetText("Hello from OMNIUM!");
        editor_->SetStyleAuto();
        editor_->SetMinHeight(400);
    }

private:
    CheckBox* CreateRadioOption(UIElement* parent, const ea::string& label, bool checked)
    {
        auto* box = parent->CreateChild<CheckBox>();
        box->SetStyleAuto();
        box->SetChecked(checked);
        auto* text = parent->CreateChild<Text>();
        text->SetText(label);
        text->SetStyleAuto();
        return box;
    }

    void HandleClear(StringHash, VariantMap&)
    {
        if (editor_) editor_->SetText("");
    }

    void HandleRadioToggle(StringHash, VariantMap& eventData)
    {
        auto* clicked = static_cast<CheckBox*>(eventData[Toggled::P_ELEMENT].GetPtr());
        if (!eventData[Toggled::P_STATE].GetBool()) return;
        if (clicked == wrapOn_) wrapOff_->SetChecked(false);
        else if (clicked == wrapOff_) wrapOn_->SetChecked(false);
    }

    LineEdit* editor_ = nullptr;
    CheckBox* wrapOn_ = nullptr;
    CheckBox* wrapOff_ = nullptr;
};

URHO3D_DEFINE_APPLICATION_MAIN(OmniumApp);
