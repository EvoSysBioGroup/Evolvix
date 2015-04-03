var $ = require('jquery');

function ajax(type, url, data, callback) {
  $.ajax({
    data: data,
    type: type,
    url: url,
    success: callback,
    error: handleAjaxError
  });

  function handleAjaxError(xhr, status, err) {
    console.log(url, status, err.toString());
  }
}

module.exports = {
  get: ajax.bind(null, 'GET'),
  put: ajax.bind(null, 'PUT'),
  post: ajax.bind(null, 'POST'),
  del: ajax.bind(null, 'DELETE')
};
