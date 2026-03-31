document.addEventListener('DOMContentLoaded', () => {
    const mainCard = document.getElementById('main-card');
    const toRegister = document.getElementById('to-register');
    const toLogin = document.getElementById('to-login');

    if (toRegister) {
        toRegister.onclick = () => {
            mainCard.classList.add('active-register');
        };
    }

    if (toLogin) {
        toLogin.onclick = () => {
            mainCard.classList.remove('active-register');
        };
    }
});