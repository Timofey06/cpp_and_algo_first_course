#pragma once
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <sstream>
#include <stdexcept>

struct UnknownParameter : std::logic_error {
  UnknownParameter() : std::logic_error("UnknownParameter") {}
};

struct AlreadyRegistered : std::logic_error {
  AlreadyRegistered() : std::logic_error("AlreadyRegistered") {}
};

struct InvalidType : std::logic_error {
  InvalidType() : std::logic_error("InvalidType") {}
};

struct InvalidConfig : std::logic_error {
  InvalidConfig() : std::logic_error("InvalidConfig") {}
};

struct BadSettingAccess : std::logic_error {
  BadSettingAccess() : std::logic_error("BadSettingAccess") {}
};


template <typename T>
T ConvertFromString(const std::string& str) {
  std::istringstream in(str);
  T value;
  in >> std::boolalpha >> value;

  return value;
}

struct GlobalSettingsNamespace {};

template <typename T>
concept ConvertibleFromString =
    requires(const std::string& str) { ConvertFromString<T>(str); };

template <typename U, typename T>
concept ConvertToT = requires(U&& value) { T(std::forward<U>(value)); };

template <typename SettingsNamespace>
class Configurator;

#pragma region Function
template <typename T>
struct FunctionHolder {
  FunctionHolder(const T& value) : value(value) {}
  FunctionHolder(T&& value) : value(std::move(value)) {}

  T value;
};

template <typename R, typename F, typename... Args>
R CallFunction(void* callable, Args... args) {
  return ((static_cast<FunctionHolder<F>*>(callable))->value)(
      std::forward<Args>(args)...);
}

template <typename F>
void DeleteFunction(void* callable) {
  delete static_cast<FunctionHolder<F>*>(callable);
}

template <typename F>
void CopyFunction(void*& callable, void* other_callable) {
  callable =
      new FunctionHolder<F>(*static_cast<FunctionHolder<F>*>(other_callable));
}

template <typename F>
class Function;

template <typename R, typename... Args>
class Function<R(Args...)> {
 private:
  using CallFunctionWrapperT = R (*)(void*, Args...);
  using DeleteFunctionWrapperT = void (*)(void*);
  using CopyFunctionWrapperT = void (*)(void*&, void*);

 public:
  template <typename F>
  Function(F func) {
    callable_ = static_cast<void*>(new FunctionHolder<F>(func));
    call_function_wrapper_ = &CallFunction<R, F, Args...>;
    delete_function_wrapper_ = &DeleteFunction<F>;
    copy_function_wrapper_ = &CopyFunction<F>;
  }

  Function(const Function& other) {
    call_function_wrapper_ = other.call_function_wrapper_;
    delete_function_wrapper_ = other.delete_function_wrapper_;
    copy_function_wrapper_ = other.copy_function_wrapper_;

    copy_function_wrapper_(callable_, other.callable_);
  }

  Function& operator=(const Function& other) {
    if (this == std::addressof(other)) {
      return *this;
    }
    delete_function_wrapper_(callable_);
    other.copy_function_wrapper_(callable_, other.callable_);

    call_function_wrapper_ = other.call_function_wrapper_;
    delete_function_wrapper_ = other.delete_function_wrapper_;
    copy_function_wrapper_ = other.copy_function_wrapper_;
    return *this;
  }

  ~Function() {
    if (delete_function_wrapper_ != nullptr) {
      delete_function_wrapper_(callable_);
    }
  }

  R operator()(Args... args) {
    return call_function_wrapper_(callable_, std::forward<Args>(args)...);
  }

 private:
  void* callable_ = nullptr;
  CallFunctionWrapperT call_function_wrapper_ = nullptr;
  DeleteFunctionWrapperT delete_function_wrapper_ = nullptr;
  CopyFunctionWrapperT copy_function_wrapper_ = nullptr;
};
#pragma endregion

class SettingBase {
 public:
  using TypeIndex = const char*;
  SettingBase(std::string_view name, std::string_view help, TypeIndex type_ptr)
      : name_(name), help_(help), type_(type_ptr) {}
  ~SettingBase() = default;
  const std::string& GetHelp() const { return help_; }

 protected:
  template <typename Namespace>
  friend class Configurator;

  void CallDrop() { drop_(); }
  void CallSetStringValue(const std::string& value) { set_value_(value); }

  TypeIndex type_;
  std::string name_;
  std::string help_;
  Function<void()> drop_ = []() {};
  Function<void(const std::string&)> set_value_ = [](const std::string&) {};
};

template <typename T, typename SettingsNamespace = GlobalSettingsNamespace>
  requires ConvertibleFromString<T>
class Setting : public SettingBase {
 public:
  template <typename U, typename Lambda>
    requires ConvertToT<U, T>
  Setting(
      std::string_view name, U&& value, std::string_view help = "",
      Lambda&& lambd = [](const T&) {});

  Setting(std::string_view name, std::string_view help = "");

  ~Setting();

  bool HasValue() const { return value_ != nullptr; }
  const T& GetValue() const;
  template <typename U>
    requires ConvertToT<U, T>
  void SetValue(U&& value);
  void SetStringValue(const std::string& value);

 private:
  template <typename Namespace>
  friend class Configurator;

  template <typename U>
    requires ConvertToT<U, T>
  void Init(U&& value);
  void Drop();
  void AddToConfig();
  T&& GetRValue();

  static char* Type() {
    static char type;
    return &type;
  }

  Function<void(const T&)> callback_;
  std::unique_ptr<T> value_ = nullptr;
};

#pragma region Setting
template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
T&& Setting<T, SettingsNamespace>::GetRValue() {
  return std::move(*value_);
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
template <typename U, typename Lambda>
  requires ConvertToT<U, T>
Setting<T, SettingsNamespace>::Setting(std::string_view name, U&& value,
                                       std::string_view help, Lambda&& lambd)
    : SettingBase(name, help, Type()), callback_(std::forward<Lambda>(lambd)) {
  AddToConfig();
  Init(std::forward<U>(value));
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
Setting<T, SettingsNamespace>::Setting(std::string_view name,
                                       std::string_view help)
    : SettingBase(name, help, Type()), callback_([](const T&) {}) {
  AddToConfig();
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
Setting<T, SettingsNamespace>::~Setting() {
  Drop();
  Configurator<SettingsNamespace>::DeleteSetting(SettingBase::name_);
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
const T& Setting<T, SettingsNamespace>::GetValue() const {
  if (!HasValue()) {
    throw BadSettingAccess();
  }
  return *value_;
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
template <typename U>
  requires ConvertToT<U, T>
void Setting<T, SettingsNamespace>::SetValue(U&& value) {
  Init(std::forward<U>(value));
  callback_(*value_);
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
void Setting<T, SettingsNamespace>::SetStringValue(const std::string& value) {
  Init(ConvertFromString<T>(value));
  callback_(*value_);
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
template <typename U>
  requires ConvertToT<U, T>
void Setting<T, SettingsNamespace>::Init(U&& value) {
  value_ = std::make_unique<T>(std::forward<U>(value));
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
void Setting<T, SettingsNamespace>::Drop() {
  if (value_) {
    value_.reset(nullptr);
  }
}

template <typename T, typename SettingsNamespace>
  requires ConvertibleFromString<T>
void Setting<T, SettingsNamespace>::AddToConfig() {
  if (Configurator<SettingsNamespace>::Settings().contains(name_)) {
    throw AlreadyRegistered();
  }
  SettingBase::drop_ = [this]() { this->Drop(); };
  SettingBase::set_value_ = [this](const std::string& val) {
    this->SetStringValue(val);
  };
  Configurator<SettingsNamespace>::Settings()[name_] = this;
  Configurator<SettingsNamespace>::Helps()[name_] = help_;
}
#pragma endregion

template <typename SettingsNamespace = GlobalSettingsNamespace>
class Configurator {
 public:
  using HelpMap = std::unordered_map<std::string, std::string>;

  static Configurator& GetInstance() {
    static Configurator conf;
    return conf;
  }

  Configurator(const Configurator&) = delete;
  Configurator(Configurator&&) = delete;
  Configurator& operator=(const Configurator&) = delete;
  Configurator& operator=(Configurator&&) = delete;
  ~Configurator() = default;

  template <typename T>
  void SetValue(const std::string& name, T&& value);

  template <typename T>
    requires(std::copy_constructible<T>)
  std::optional<T> GetValue(const std::string& name);

  template <typename T>
    requires(!std::copy_constructible<T>)
  std::optional<T> GetValue(const std::string& name);

  void Drop(const std::string& name);
  const HelpMap& GetHelp() { return Helps(); }
  const std::string& GetHelp(const std::string& name);

  void Init(const std::unordered_map<std::string, std::string>& values);

 private:
  using SettingMap = std::unordered_map<std::string, SettingBase*>;

  template <typename T, typename Namespace>
    requires ConvertibleFromString<T>
  friend class Setting;

  Configurator() = default;

  static HelpMap& Helps() {
    static HelpMap helps_map;
    return helps_map;
  }
  static SettingMap& Settings() {
    static SettingMap settings_map;
    return settings_map;
  }
  static void DeleteSetting(const std::string& name) {
    if (Configurator<SettingsNamespace>::Settings().contains(name)) {
      Configurator<SettingsNamespace>::Settings().erase(name);
    }
    if (Configurator<SettingsNamespace>::Helps().contains(name)) {
      Configurator<SettingsNamespace>::Helps().erase(name);
    }
  }

  template <typename T>
  Setting<T, SettingsNamespace>* GetSetting(const std::string& name);
};

#pragma region Configurator
template <typename SettingsNamespace>
template <typename T>
Setting<T, SettingsNamespace>* Configurator<SettingsNamespace>::GetSetting(
    const std::string& name) {
  if (!Settings().contains(name)) {
    throw UnknownParameter();
  }
  SettingBase* base = Settings()[name];
  if (base->type_ != Setting<T, SettingsNamespace>::Type()) {
    throw InvalidType();
  }
  Setting<T, SettingsNamespace>* setting =
      static_cast<Setting<T, SettingsNamespace>*>(base);
  return setting;
}

template <typename SettingsNamespace>
template <typename T>
void Configurator<SettingsNamespace>::SetValue(const std::string& name,
                                               T&& value) {
  Setting<T, SettingsNamespace>* setting = GetSetting<T>(name);
  setting->SetValue(std::forward<T>(value));
}

template <typename SettingsNamespace>
template <typename T>
  requires(std::copy_constructible<T>)
std::optional<T> Configurator<SettingsNamespace>::GetValue(
    const std::string& name) {
  Setting<T, SettingsNamespace>* setting = GetSetting<T>(name);
  if (setting->HasValue()) {
    return setting->GetValue();
  }
  return std::nullopt;
}

template <typename SettingsNamespace>
template <typename T>
  requires(!std::copy_constructible<T>)
std::optional<T> Configurator<SettingsNamespace>::GetValue(
    const std::string& name) {
  Setting<T, SettingsNamespace>* setting = GetSetting<T>(name);
  if (setting->HasValue()) {
    return std::move(setting->GetRValue());
  }
  return std::nullopt;
}

template <typename SettingsNamespace>
void Configurator<SettingsNamespace>::Drop(const std::string& name) {
  if (!Settings().contains(name)) {
    throw UnknownParameter();
  }
  SettingBase* setting = Settings()[name];
  setting->CallDrop();
}

template <typename SettingsNamespace>
const std::string& Configurator<SettingsNamespace>::GetHelp(
    const std::string& name) {
  if (!Settings().contains(name)) {
    throw UnknownParameter();
  }
  return Helps()[name];
}

template <typename SettingsNamespace>
void Configurator<SettingsNamespace>::Init(
    const std::unordered_map<std::string, std::string>& values) {
  for (const auto& it : values) {
    if (!Settings().contains(it.first)) {
      throw InvalidConfig();
    }
    SettingBase* setting = Settings()[it.first];
    setting->CallSetStringValue(it.second);
  }
}
#pragma endregion
