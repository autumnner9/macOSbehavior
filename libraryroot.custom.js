const updateFocus = () => {
  document.documentElement.classList.toggle("window-unfocused", !document.hasFocus());
};

window.addEventListener("focus", updateFocus);
window.addEventListener("blur", updateFocus);
updateFocus();
