module.exports = function (url) {
  return function (e) {
    if (e.metaKey || e.ctrlKey || e.button === 1) window.open(url, '_blank');
    else window.location.assign(url);
  };
};
